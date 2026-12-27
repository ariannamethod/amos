/* AMOS 3 hand. A second board that transmits only when AMOS tells it to:
 * it hops channels until it hears AMOS's ESP-NOW command, stays there, and
 * while the command says act=1 broadcasts 50 OFDM frames per second, so AMOS
 * sees its own act in the field. Silent 6 s after the last command (a save
 * holds AMOS's loop about 4.5 s).
 * Arianna Method / Oleg Ataeff. GPL-3.0. */
#include <stdio.h>
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "driver/temperature_sensor.h"
#include "esp_event.h"
#include "esp_now.h"
#include "esp_system.h"
#include "esp_timer.h"
#include "esp_wifi.h"
#include "nvs_flash.h"
#include "soc/soc_caps.h"

#if CONFIG_IDF_TARGET_ESP32 /* the classic ESP32 here is the T4, the only hand with a screen */
void face_start(void);
#endif

/* ponytail: the pair is fixed by MAC; pairing through NVS when there is a second AMOS */
static const uint8_t amos[6] = {0x38, 0x44, 0xbe, 0xcc, 0xbd, 0xf4};
static const uint8_t all[6] = {0xff, 0xff, 0xff, 0xff, 0xff, 0xff};
static volatile int act, told; /* told: AMOS's channel */
static volatile int64_t heard; /* us of the last command, 0 = never */

static void on_recv(const esp_now_recv_info_t *info, const uint8_t *data, int len)
{
    if (len < 2 || memcmp(info->src_addr, amos, 6)) return;
    act = data[0];
    told = data[1];
    heard = esp_timer_get_time();
}

void app_main(void)
{
#if CONFIG_IDF_TARGET_ESP32C6
    /* XIAO ESP32-C6: GPIO3 low powers the RF switch, GPIO14 low selects the ceramic antenna */
    gpio_config_t rf = {.pin_bit_mask = (1ULL << 3) | (1ULL << 14) | (1ULL << 15), .mode = GPIO_MODE_OUTPUT};
    ESP_ERROR_CHECK(gpio_config(&rf));
    gpio_set_level(3, 0);
    gpio_set_level(14, 0);
    gpio_set_level(15, 1); /* the orange user LED, lit by low: one second in thirty, a sign of life */
#endif
#if SOC_TEMP_SENSOR_SUPPORTED /* the classic ESP32 (T4) has none */
    temperature_sensor_handle_t ts;
    temperature_sensor_config_t tc = TEMPERATURE_SENSOR_CONFIG_DEFAULT(20, 100);
    ESP_ERROR_CHECK(temperature_sensor_install(&tc, &ts));
    ESP_ERROR_CHECK(temperature_sensor_enable(ts));
#endif
#if CONFIG_IDF_TARGET_ESP32
    face_start();
#endif

    printf("{\"boot\":%d}\n", (int)esp_reset_reason()); /* a hand that reboots goes silent: say why */
    ESP_ERROR_CHECK(nvs_flash_init());
    ESP_ERROR_CHECK(esp_event_loop_create_default());
    wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
    ESP_ERROR_CHECK(esp_wifi_init(&cfg));
    ESP_ERROR_CHECK(esp_wifi_set_storage(WIFI_STORAGE_RAM));
    ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_STA));
    ESP_ERROR_CHECK(esp_wifi_start());
    ESP_ERROR_CHECK(esp_now_init());
    ESP_ERROR_CHECK(esp_now_register_recv_cb(on_recv));
    esp_now_peer_info_t peer = {.channel = 0, .ifidx = WIFI_IF_STA};
    memcpy(peer.peer_addr, all, 6);
    ESP_ERROR_CHECK(esp_now_add_peer(&peer));
    /* 11b has no LLTF, so the hand speaks OFDM for AMOS's CSI */
    esp_now_rate_config_t rate = {.phymode = WIFI_PHY_MODE_11G, .rate = WIFI_PHY_RATE_6M};
    ESP_ERROR_CHECK(esp_now_set_peer_rate_config(all, &rate));

    int ch = 1, sent = 0;
    ESP_ERROR_CHECK(esp_wifi_set_channel(ch, WIFI_SECOND_CHAN_NONE));
    int64_t now = esp_timer_get_time(), hop = now + 1100000, report = now + 1000000;
    for (;;) {
        now = esp_timer_get_time();
        int64_t age = heard ? now - heard : INT64_MAX;
        if (age < 10000000 && told >= 1 && told <= 13 && ch != told) { /* heard maybe through a neighbouring channel */
            ch = told;
            esp_wifi_set_channel(ch, WIFI_SECOND_CHAN_NONE);
        }
        /* AMOS commands once a second: a dwell of 1.1 s on each channel cannot miss it */
        if (age > 10000000 && now >= hop) {
            ch = ch % 13 + 1;
            esp_wifi_set_channel(ch, WIFI_SECOND_CHAN_NONE);
            hop = now + 1100000;
        }
        if (act && age < 6000000) {
            uint8_t b = 0xa5;
            if (esp_now_send(all, &b, 1) == ESP_OK) sent++;
        }
        if (now >= report) {
            char temp[8] = "null";
#if SOC_TEMP_SENSOR_SUPPORTED
            float c = 0;
            temperature_sensor_get_celsius(ts, &c);
            snprintf(temp, sizeof temp, "%.1f", c);
#endif
#if CONFIG_IDF_TARGET_ESP32C6
            static int beat;
            gpio_set_level(15, ++beat % 30 != 0);
#endif
            printf("{\"t\":%lld,\"ch\":%d,\"act\":%d,\"age\":%lld,\"sent\":%d,\"temp\":%s,\"rst\":%d}\n", now / 1000, ch, act,
                   age == INT64_MAX ? -1LL : age / 1000, sent, temp, (int)esp_reset_reason()); /* the boot line is gone before the port opens */
            sent = 0;
            report += 1000000;
        }
        vTaskDelay(pdMS_TO_TICKS(20));
    }
}
