/* The T4's face: caveLLMan's hieroglyphs on its ILI9341, three at a time, the one that
 * would sound now in amber. IO38 switches words / glyphs / both.
 * ponytail: a gallery in caveLLMan's order; AMOS drives it once its command carries a glyph */
#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "driver/spi_master.h"
#include "esp_heap_caps.h"
#include "esp_lcd_panel_io.h"
#include "glyphs.h"

#define W 320
#define H 240
#define COL 104 /* three columns of 104 px, 4 px margins */
#define GAP 3   /* px between letters: the longest name, REMEMBER, is then exactly 104 */
enum { BG = 0x0841, INK = 0xdf1c, AMBER = 0xf507 };
static esp_lcd_panel_io_handle_t io;
static uint16_t *buf; /* one glyph of RGB565, the largest transfer */

static void cmd(int c, const uint8_t *p, int n) { esp_lcd_panel_io_tx_param(io, c, p, n); }
static uint16_t px(uint16_t c) { return c >> 8 | c << 8; } /* the panel takes RGB565 big-endian */

static void box(int x, int y, int w, int h) /* a parameter write waits for the last pixels, so buf is free after it */
{
    uint8_t cx[] = {x >> 8, x, (x + w - 1) >> 8, x + w - 1}, ry[] = {y >> 8, y, (y + h - 1) >> 8, y + h - 1};
    cmd(0x2a, cx, 4);
    cmd(0x2b, ry, 4);
}

static void send(int n) { esp_lcd_panel_io_tx_color(io, 0x2c, buf, n * 2); }

static void clear(void)
{
    const int rows = GLYPH_SIDE * GLYPH_SIDE / W;
    for (int y = 0; y < H; y += rows) {
        int h = y + rows > H ? H - y : rows;
        box(0, y, W, h);
        for (int i = 0; i < W * h; i++) buf[i] = px(BG);
        send(W * h);
    }
}

static void glyph(int g, int x, int y, uint16_t c)
{
    box(x, y, GLYPH_SIDE, GLYPH_SIDE);
    for (int i = 0; i < GLYPH_SIDE * GLYPH_SIDE; i++) buf[i] = px(glyph_bits[g][i >> 3] >> (7 - (i & 7)) & 1 ? c : BG);
    send(GLYPH_SIDE * GLYPH_SIDE);
}

static int wide(const char *s)
{
    int w = -GAP;
    for (; *s; s++) w += letter_w[(*s | 32) - 'a'] + GAP;
    return w;
}

/* centred in a COL x h box at x, y; the whole box is repainted, so a short word leaves nothing of a tall one */
static void word(const char *s, int x, int y, int sc, int h, uint16_t c)
{
    int at = (COL - wide(s) * sc) / 2, top = (h - LETTER_H * sc) / 2;
    box(x, y, COL, h);
    for (int i = 0; i < COL * h; i++) buf[i] = px(BG);
    for (; *s; s++) {
        int k = (*s | 32) - 'a', lw = letter_w[k];
        const uint8_t *b = letter_bits + letter_at[k];
        for (int r = 0; r < LETTER_H * sc; r++)
            for (int q = 0; q < lw * sc; q++)
                if (at + q >= 0 && at + q < COL && b[r / sc * ((lw + 7) / 8) + q / sc / 8] >> (7 - q / sc % 8) & 1) buf[(top + r) * COL + at + q] = px(c);
        at += (lw + GAP) * sc;
    }
    send(COL * h);
}

static void face(void *arg)
{
    int mode = 2, page = 0, k = 0, was = 1; /* 0 words, 1 glyphs, 2 both */
    clear();
    for (int tick = 0;; tick++) {
        int b = gpio_get_level(38);
        if (!b && was) {
            mode = (mode + 1) % 3;
            clear();
            tick = 0;
            printf("{\"face\":%d}\n", mode);
        }
        was = b;
        if (tick % 20 == 0) { /* once a second at 50 ms a tick */
            int sc = mode == 0 ? 2 : 1; /* one size for the page: double only if all three fit */
            for (int i = 0; i < 3; i++)
                if (2 * wide(glyph_name[(page * 3 + i) % GLYPH_N]) > COL) sc = 1;
            for (int i = 0; i < 3; i++) {
                int g = (page * 3 + i) % GLYPH_N, x = 4 + i * COL;
                uint16_t c = i == k ? AMBER : INK;
                if (mode != 0) glyph(g, x + (COL - GLYPH_SIDE) / 2, mode == 1 ? 72 : 44, c);
                if (mode != 1) word(glyph_name[g], x, mode == 0 ? 96 : 156, sc, mode == 0 ? 2 * LETTER_H : LETTER_H, c);
            }
            if (++k == 3) k = 0, page++;
        }
        vTaskDelay(pdMS_TO_TICKS(50));
    }
}

void face_start(void)
{
    /* T4 V1.3: MOSI 23, SCLK 18, CS 27, DC 32, RST 5, backlight 4 (LilyGO's pin map) */
    gpio_config_t out = {.pin_bit_mask = 1ULL << 4 | 1ULL << 5, .mode = GPIO_MODE_OUTPUT};
    gpio_config_t in = {.pin_bit_mask = 1ULL << 38, .mode = GPIO_MODE_INPUT};
    ESP_ERROR_CHECK(gpio_config(&out));
    ESP_ERROR_CHECK(gpio_config(&in));
    spi_bus_config_t bus = {.mosi_io_num = 23, .miso_io_num = -1, .sclk_io_num = 18, .quadwp_io_num = -1, .quadhd_io_num = -1,
                            .max_transfer_sz = GLYPH_SIDE * GLYPH_SIDE * 2};
    ESP_ERROR_CHECK(spi_bus_initialize(SPI3_HOST, &bus, SPI_DMA_CH_AUTO));
    esp_lcd_panel_io_spi_config_t cfg = {.dc_gpio_num = 32, .cs_gpio_num = 27, .pclk_hz = 40000000, .lcd_cmd_bits = 8,
                                         .lcd_param_bits = 8, .trans_queue_depth = 2};
    ESP_ERROR_CHECK(esp_lcd_new_panel_io_spi((esp_lcd_spi_bus_handle_t)SPI3_HOST, &cfg, &io));
    buf = heap_caps_malloc(GLYPH_SIDE * GLYPH_SIDE * 2, MALLOC_CAP_DMA);
    if (!buf) abort();
    gpio_set_level(5, 0);
    vTaskDelay(pdMS_TO_TICKS(10));
    gpio_set_level(5, 1);
    vTaskDelay(pdMS_TO_TICKS(120));
    cmd(0x11, NULL, 0); /* sleep out */
    vTaskDelay(pdMS_TO_TICKS(120));
    cmd(0x3a, (const uint8_t[]){0x55}, 1); /* 16 bits a pixel */
    cmd(0x36, (const uint8_t[]){0x28}, 1); /* landscape, BGR */
    cmd(0x29, NULL, 0);                    /* display on */
    gpio_set_level(4, 1);
    xTaskCreatePinnedToCore(face, "face", 4096, NULL, 1, NULL, 1);
}
