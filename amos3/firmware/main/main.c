/* AMOS 3 eye. The board listens to the air without joining any network:
 * it locks onto the strongest access point, keeps the channel state of that
 * one transmitter, and once per second prints how much the channel moved.
 * That motion is the observation of the AMOS subject living on the board.
 * Arianna Method / Oleg Ataeff. GPL-3.0. */
#define AMOS_NO_MAIN
#include "../../../amos.c" /* the AMOS subject, included unchanged */
#include "life.h"
#include <math.h>
#include <stdio.h>
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/rmt_tx.h"
#include "driver/temperature_sensor.h"
#include "esp_event.h"
#include "esp_heap_caps.h"
#include "esp_now.h"
#include "esp_random.h"
#include "esp_system.h"
#include "esp_timer.h"
#include "esp_vfs_fat.h"
#include "esp_wifi.h"
#include "nvs_flash.h"

#define SC 64 /* LLTF subcarriers: bytes are (imag, real) for 0..31, then -32..-1 */

static uint8_t bssid[6];
static int locked;
static portMUX_TYPE lock = portMUX_INITIALIZER_UNLOCKED;
/* ponytail: the hands are fixed by MAC; a new hand is one more line here and a flash of AMOS */
static const uint8_t hands[][6] = {
    {0x7c, 0x0c, 0x5f, 0xdc, 0xf5, 0x40}, /* Teddy, XIAO ESP32-C6: the hand of steps 4a and the link */
    {0x44, 0xb1, 0x76, 0xce, 0x20, 0xd4}, /* ESP32-S3-N16R8 stick */
    {0xe0, 0x72, 0xa1, 0xd5, 0x4b, 0x18}, /* ESP32-S3-N16R8 stick */
    {0x2c, 0xbc, 0xbb, 0xa8, 0x01, 0xa0}, /* LilyGO T4 V1.3, classic ESP32 */
};
#define NH (int)(sizeof hands / sizeof *hands)
/* h[i]: hand i's frames, each a second eye on the field between two boards */
static struct { int n, rssi; float s[SC], q[SC]; struct { int frames, n, rssi; float s[SC], q[SC]; } h[NH]; } win;
static struct { uint8_t mac[6]; int n; } heard[16];
static int heard_count;

/* The board's red power LED burnt out on 12-05; the RGB LED on GPIO38 blinks
 * red for one step in thirty instead (byte 0 lights red here), a sign the loop is alive. */
static rmt_channel_handle_t led;
static rmt_encoder_handle_t bits;
static void blink(int on)
{
    static uint8_t grb[3]; /* RMT reads it after the call returns */
    static const rmt_transmit_config_t once = {0};
    grb[0] = on ? 16 : 0;
    rmt_transmit(led, bits, grb, 3, &once);
}

/* Data subcarriers +2..+26 and -26..-1; DC, guards and the first word
 * (invalid on some frames) are skipped. */
static int used(int k) { return (k >= 2 && k <= 26) || k >= 38; }

/* One frame's amplitudes over the used subcarriers, divided by their mean;
 * 0 when the frame carries no usable LLTF. */
static int amplitudes(const wifi_csi_info_t *d, float *a)
{
    if (d->len < 2 * SC) return 0;
    float mean = 0;
    for (int k = 0; k < SC; k++) {
        if (!used(k)) continue;
        float im = d->buf[2 * k], re = d->buf[2 * k + 1];
        a[k] = sqrtf(re * re + im * im);
        mean += a[k];
    }
    if (mean <= 0) return 0;
    mean /= 51; /* ponytail: per-frame mean removes the receiver's automatic gain */
    for (int k = 0; k < SC; k++) if (used(k)) a[k] /= mean;
    return 1;
}

/* Mean temporal coefficient of variation across the used subcarriers. */
static float cv(const float *s, const float *q, int n)
{
    float motion = 0;
    for (int k = 0; k < SC; k++) {
        if (!used(k)) continue;
        float m = s[k] / n, v = q[k] / n - m * m;
        if (m > 0) motion += sqrtf(v > 0 ? v : 0) / m;
    }
    return motion / 51;
}

static void on_csi(void *ctx, wifi_csi_info_t *d)
{
    float a[SC];
    for (int i = 0; i < NH; i++) { /* a hand is counted apart: never the eye's lock, never its motion */
        if (memcmp(d->mac, hands[i], 6)) continue;
        int ok = amplitudes(d, a);
        portENTER_CRITICAL(&lock);
        win.h[i].frames++;
        if (ok) {
            for (int k = 0; k < SC; k++) if (used(k)) { win.h[i].s[k] += a[k]; win.h[i].q[k] += a[k] * a[k]; }
            win.h[i].n++;
            win.h[i].rssi += d->rx_ctrl.rssi;
        }
        portEXIT_CRITICAL(&lock);
        return;
    }
    if (!locked) { /* count which transmitters actually deliver CSI on this channel */
        portENTER_CRITICAL(&lock);
        int i = 0;
        while (i < heard_count && memcmp(heard[i].mac, d->mac, 6)) i++;
        if (i == heard_count && heard_count < 16) memcpy(heard[heard_count++].mac, d->mac, 6);
        if (i < heard_count) heard[i].n++;
        portEXIT_CRITICAL(&lock);
        return;
    }
    if (memcmp(d->mac, bssid, 6) || !amplitudes(d, a)) return;
    portENTER_CRITICAL(&lock);
    for (int k = 0; k < SC; k++) if (used(k)) { win.s[k] += a[k]; win.q[k] += a[k] * a[k]; }
    win.n++;
    win.rssi += d->rx_ctrl.rssi;
    portEXIT_CRITICAL(&lock);
}

/* The strongest access point chooses the channel. A strong BSSID can still
 * deliver no CSI (a virtual BSSID of the same radio did), so the lock goes to
 * the transmitter that delivers the most CSI frames in 3 s. */
static uint8_t strongest_channel(void)
{
    static wifi_ap_record_t ap[20];
    for (;;) {
        wifi_scan_config_t sc = {0};
        ESP_ERROR_CHECK(esp_wifi_scan_start(&sc, true));
        uint16_t n = 20;
        ESP_ERROR_CHECK(esp_wifi_scan_get_ap_records(&n, ap));
        if (n) {
            int b = 0;
            for (int i = 1; i < n; i++) if (ap[i].rssi > ap[b].rssi) b = i;
            printf("{\"ch\":%d,\"rssi\":%d,\"aps\":%d}\n", ap[b].primary, ap[b].rssi, n);
            return ap[b].primary;
        }
        printf("{\"ch\":null,\"aps\":0}\n");
        vTaskDelay(pdMS_TO_TICKS(5000));
    }
}

/* A life that wakes keeps its transmitter when it still hears it: the one
 * locked before is remembered in NVS and wins over a busier stranger. */
static void lock_busiest(void)
{
    uint8_t kept[6];
    size_t len = sizeof kept;
    nvs_handle_t nv;
    ESP_ERROR_CHECK(nvs_open("amos3", NVS_READWRITE, &nv));
    int known = nvs_get_blob(nv, "lock", kept, &len) == ESP_OK && len == 6;
    for (;;) {
        vTaskDelay(pdMS_TO_TICKS(3000));
        portENTER_CRITICAL(&lock);
        int b = -1, k = 0;
        for (int i = 0; i < heard_count; i++) {
            if (known && heard[i].n >= 6 && !memcmp(heard[i].mac, kept, 6)) { b = i; k = 1; break; } /* 2 frames/s, the eye's minimum */
            if (b < 0 || heard[i].n > heard[b].n) b = i;
        }
        if (b >= 0) { memcpy(bssid, heard[b].mac, 6); locked = 1; }
        portEXIT_CRITICAL(&lock);
        if (b >= 0) {
            if (!k) { nvs_set_blob(nv, "lock", bssid, 6); nvs_commit(nv); }
            nvs_close(nv);
            printf("{\"lock\":\"%02x:%02x:%02x:%02x:%02x:%02x\",\"frames\":%d,\"heard\":%d,\"kept\":%d}\n",
                   bssid[0], bssid[1], bssid[2], bssid[3], bssid[4], bssid[5], heard[b].n, heard_count, k);
            return;
        }
        printf("{\"lock\":null,\"heard\":0}\n");
    }
}

void app_main(void)
{
    rmt_tx_channel_config_t rc = {.gpio_num = 38, .clk_src = RMT_CLK_SRC_DEFAULT, .resolution_hz = 10000000,
                                  .mem_block_symbols = 48, .trans_queue_depth = 1};
    ESP_ERROR_CHECK(rmt_new_tx_channel(&rc, &led));
    rmt_bytes_encoder_config_t bc = {.bit0 = {.level0 = 1, .duration0 = 3, .level1 = 0, .duration1 = 9}, /* 0.3/0.9 us */
                                     .bit1 = {.level0 = 1, .duration0 = 9, .level1 = 0, .duration1 = 3},
                                     .flags.msb_first = 1};
    ESP_ERROR_CHECK(rmt_new_bytes_encoder(&bc, &bits));
    ESP_ERROR_CHECK(rmt_enable(led));
    blink(0);
    temperature_sensor_handle_t ts;
    temperature_sensor_config_t tc = TEMPERATURE_SENSOR_CONFIG_DEFAULT(20, 100);
    ESP_ERROR_CHECK(temperature_sensor_install(&tc, &ts));
    ESP_ERROR_CHECK(temperature_sensor_enable(ts));

    ESP_ERROR_CHECK(nvs_flash_init());
    ESP_ERROR_CHECK(esp_event_loop_create_default());
    wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
    ESP_ERROR_CHECK(esp_wifi_init(&cfg));
    ESP_ERROR_CHECK(esp_wifi_set_storage(WIFI_STORAGE_RAM));
    ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_STA));
    ESP_ERROR_CHECK(esp_wifi_start());
    ESP_ERROR_CHECK(esp_now_init());
    esp_now_peer_info_t peer = {.channel = 0, .ifidx = WIFI_IF_STA}; /* 0: the eye's channel */
    for (int i = 0; i < NH; i++) {
        memcpy(peer.peer_addr, hands[i], 6);
        ESP_ERROR_CHECK(esp_now_add_peer(&peer));
    }

    uint8_t ch = strongest_channel();
    ESP_ERROR_CHECK(esp_wifi_set_promiscuous(true));
    ESP_ERROR_CHECK(esp_wifi_set_channel(ch, WIFI_SECOND_CHAN_NONE));
    wifi_csi_config_t csi = {.lltf_en = true};
    ESP_ERROR_CHECK(esp_wifi_set_csi_config(&csi));
    ESP_ERROR_CHECK(esp_wifi_set_csi_rx_cb(on_csi, NULL));
    ESP_ERROR_CHECK(esp_wifi_set_csi(true));
    lock_busiest();

    /* x0 = motion of the field; x1 is reserved for the hand's channel, x2 for load.
     * Without a hand every action is 0. The life sits in PSRAM and is saved to
     * the `life` partition every 60 steps; world.tick counts the steps. */
    static wl_handle_t wl;
    esp_vfs_fat_mount_config_t mount = {.format_if_mount_failed = true, .max_files = 2, .allocation_unit_size = 4096};
    ESP_ERROR_CHECK(esp_vfs_fat_spiflash_mount_rw_wl("/life", "life", &mount, &wl));
    Snapshot *life = heap_caps_malloc(sizeof *life, MALLOC_CAP_SPIRAM);
    if (!life) abort();
    Subject *amos = &life->subject;
    int next, rejected, reset = (int)esp_reset_reason();
    if (life_load(life, "/life", &next, &rejected)) {
        printf("{\"wake\":\"%016llx\",\"tick\":%llu,\"glyphs\":%d,\"rejected\":%d,\"reset\":%d}\n",
               (unsigned long long)life->seed, (unsigned long long)life->world.tick, amos->glyph.count, rejected, reset);
    } else {
        uint64_t seed = ((uint64_t)esp_random() << 32) | esp_random();
        snapshot_init(life, seed, AMOS_NORMAL);
        amos->glyph.enabled = GLYPH_EVENTS;
        amos->glyph.learning = 1;
        printf("{\"birth\":\"%016llx\",\"rejected\":%d,\"reset\":%d}\n", (unsigned long long)seed, rejected, reset);
    }
    Observation seen;
    int alive = 0, act = 0;

    for (;;) {
        vTaskDelay(pdMS_TO_TICKS(1000));
        static typeof(win) w;
        portENTER_CRITICAL(&lock);
        w = win;
        memset(&win, 0, sizeof win);
        portEXIT_CRITICAL(&lock);
        /* ponytail: step 4a commands the hand 30 s on, 30 s off; the subject takes the act over in 4b */
        int was = act;
#ifdef CONFIG_AMOS3_HAND_ON
        act = 1; /* link test: the hand transmits all the time */
#else
        act = (int)(esp_timer_get_time() / 30000000) & 1;
#endif
        uint8_t cmd[2] = {act, ch}; /* the channel too: neighbouring channels overlap, the hand must not settle on one */
        esp_now_send(NULL, cmd, 2); /* NULL: every peer, and the peers are the hands */
        static int beat;
        blink(++beat % 30 == 0);
        float temp = 0;
        temperature_sensor_get_celsius(ts, &temp);
        float motion = w.n > 1 ? cv(w.s, w.q, w.n) : 0, hm = 0;
        int hrssi = 0;
        char links[40 * NH], *p = links; /* every hand as [frames, n, rssi, motion]; hand/hn/hrssi/hm stay hand 0's */
        for (int i = 0; i < NH; i++) {
            float m = w.h[i].n > 1 ? cv(w.h[i].s, w.h[i].q, w.h[i].n) : 0;
            int r = w.h[i].n ? w.h[i].rssi / w.h[i].n : 0;
            if (!i) { hm = m; hrssi = r; }
            p += snprintf(p, links + sizeof links - p, "%s[%d,%d,%d,%.4f]", i ? "," : "", w.h[i].frames, w.h[i].n, r, m);
        }
        if (w.n < 2) {
            printf("{\"t\":%lld,\"n\":%d,\"act\":%d,\"hand\":%d,\"hn\":%d,\"hrssi\":%d,\"hm\":%.4f,\"links\":[%s],\"temp\":%.1f}\n",
                   esp_timer_get_time() / 1000, w.n, was, w.h[0].frames, w.h[0].n, hrssi, hm, links, temp);
            continue;
        }
        Observation now = {{motion, 0., 0.}};
        double err = 0.;
        int learned = alive;
        if (alive) {
            Transition t;
            subject_learn(amos, &seen, 0., &now, ++life->world.tick, &t);
            err = now.x[0] - t.predicted[0];
        }
        subject_observe(amos, &now);
        seen = now;
        alive = 1;
        const double *mix = amos->glyph.sequence + AMOS_K - AMOS_G;
        int glyph = 0;
        for (int i = 1; i < AMOS_G; i++) if (mix[i] > mix[glyph]) glyph = i;
        printf("{\"t\":%lld,\"n\":%d,\"rssi\":%d,\"motion\":%.4f,\"glyph\":%d,\"glyphs\":%d,\"fam\":%.3f,\"err\":%.4f,\"act\":%d,\"hand\":%d,\"hn\":%d,\"hrssi\":%d,\"hm\":%.4f,\"links\":[%s],\"temp\":%.1f,\"stack\":%u}\n",
               esp_timer_get_time() / 1000, w.n, w.rssi / w.n, motion, glyph, amos->glyph.count,
               amos->glyph.familiarity[AMOS_L - 1], err, was, w.h[0].frames, w.h[0].n, hrssi, hm, links, temp,
               (unsigned)uxTaskGetStackHighWaterMark(NULL));
        if (learned && life->world.tick % 60 == 0) {
            int64_t t0 = esp_timer_get_time();
            int ok = life_save(life, "/life", &next);
            printf("{\"saved\":%d,\"seed\":\"%016llx\",\"tick\":%llu,\"ms\":%lld}\n", ok, (unsigned long long)life->seed,
                   (unsigned long long)life->world.tick, (esp_timer_get_time() - t0) / 1000);
        }
    }
}
