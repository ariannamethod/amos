/* AMOS 3 eye. The board listens to the air without joining any network:
 * it locks onto the strongest access point, keeps the channel state of that
 * one transmitter, and once per second prints how much the channel moved.
 * Arianna Method / Oleg Ataeff. GPL-3.0. */
#include <math.h>
#include <stdio.h>
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_event.h"
#include "esp_timer.h"
#include "esp_wifi.h"
#include "nvs_flash.h"

#define SC 64 /* LLTF subcarriers: bytes are (imag, real) for 0..31, then -32..-1 */

static uint8_t bssid[6];
static portMUX_TYPE lock = portMUX_INITIALIZER_UNLOCKED;
static struct { int n, rssi; float s[SC], q[SC]; } win;

/* Data subcarriers +2..+26 and -26..-1; DC, guards and the first word
 * (invalid on some frames) are skipped. */
static int used(int k) { return (k >= 2 && k <= 26) || k >= 38; }

static void on_csi(void *ctx, wifi_csi_info_t *d)
{
    if (memcmp(d->mac, bssid, 6) || d->len < 2 * SC) return;
    float a[SC], mean = 0;
    for (int k = 0; k < SC; k++) {
        if (!used(k)) continue;
        float im = d->buf[2 * k], re = d->buf[2 * k + 1];
        a[k] = sqrtf(re * re + im * im);
        mean += a[k];
    }
    if (mean <= 0) return;
    mean /= 51; /* ponytail: per-frame mean removes the receiver's automatic gain */
    portENTER_CRITICAL(&lock);
    for (int k = 0; k < SC; k++) if (used(k)) { float x = a[k] / mean; win.s[k] += x; win.q[k] += x * x; }
    win.n++;
    win.rssi += d->rx_ctrl.rssi;
    portEXIT_CRITICAL(&lock);
}

static uint8_t lock_strongest(void)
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
            memcpy(bssid, ap[b].bssid, 6);
            printf("{\"lock\":\"%02x:%02x:%02x:%02x:%02x:%02x\",\"ch\":%d,\"rssi\":%d,\"aps\":%d}\n",
                   bssid[0], bssid[1], bssid[2], bssid[3], bssid[4], bssid[5], ap[b].primary, ap[b].rssi, n);
            return ap[b].primary;
        }
        printf("{\"lock\":null,\"aps\":0}\n");
        vTaskDelay(pdMS_TO_TICKS(5000));
    }
}

void app_main(void)
{
    ESP_ERROR_CHECK(nvs_flash_init());
    ESP_ERROR_CHECK(esp_event_loop_create_default());
    wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
    ESP_ERROR_CHECK(esp_wifi_init(&cfg));
    ESP_ERROR_CHECK(esp_wifi_set_storage(WIFI_STORAGE_RAM));
    ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_STA));
    ESP_ERROR_CHECK(esp_wifi_start());

    uint8_t ch = lock_strongest();
    ESP_ERROR_CHECK(esp_wifi_set_promiscuous(true));
    ESP_ERROR_CHECK(esp_wifi_set_channel(ch, WIFI_SECOND_CHAN_NONE));
    wifi_csi_config_t csi = {.lltf_en = true};
    ESP_ERROR_CHECK(esp_wifi_set_csi_config(&csi));
    ESP_ERROR_CHECK(esp_wifi_set_csi_rx_cb(on_csi, NULL));
    ESP_ERROR_CHECK(esp_wifi_set_csi(true));

    for (;;) {
        vTaskDelay(pdMS_TO_TICKS(1000));
        static typeof(win) w;
        portENTER_CRITICAL(&lock);
        w = win;
        memset(&win, 0, sizeof win);
        portEXIT_CRITICAL(&lock);
        float motion = 0;
        if (w.n > 1) {
            for (int k = 0; k < SC; k++) {
                if (!used(k)) continue;
                float m = w.s[k] / w.n, v = w.q[k] / w.n - m * m;
                if (m > 0) motion += sqrtf(v > 0 ? v : 0) / m;
            }
            motion /= 51;
        }
        printf("{\"t\":%lld,\"n\":%d,\"rssi\":%d,\"motion\":%.4f}\n",
               esp_timer_get_time() / 1000, w.n, w.n ? w.rssi / w.n : 0, motion);
    }
}
