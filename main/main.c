#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "driver/spi_master.h"
#include "esp_chip_info.h"
#include "esp_check.h"
#include "esp_err.h"
#include "esp_flash.h"
#include "esp_heap_caps.h"
#include "esp_lcd_panel_io.h"
#include "esp_lcd_panel_ops.h"
#include "esp_lcd_panel_vendor.h"
#include "esp_log.h"
#include "esp_system.h"

#include "board_pins.h"

#define SCREEN_W 320
#define SCREEN_H 170
#define LCD_HOST SPI3_HOST
#define LCD_PIXEL_CLOCK_HZ (40 * 1000 * 1000)
#define LCD_BUF_SIZE (SCREEN_W * SCREEN_H)

static const char *TAG = "dotch1r";
static esp_lcd_panel_handle_t s_panel;
static uint16_t *s_frame;

static uint16_t rgb565(uint8_t r, uint8_t g, uint8_t b)
{
    return (uint16_t)(((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3));
}

static void fill_rect(int x, int y, int w, int h, uint16_t color)
{
    if (!s_frame) return;
    if (x < 0) { w += x; x = 0; }
    if (y < 0) { h += y; y = 0; }
    if (x + w > SCREEN_W) w = SCREEN_W - x;
    if (y + h > SCREEN_H) h = SCREEN_H - y;
    if (w <= 0 || h <= 0) return;
    for (int yy = y; yy < y + h; ++yy) {
        for (int xx = x; xx < x + w; ++xx) s_frame[yy * SCREEN_W + xx] = color;
    }
}

/* Compact 5x7 font. Each byte is one vertical column, least significant bit at top. */
static const uint8_t *glyph(char c)
{
    static const uint8_t blank[5] = {0,0,0,0,0};
    static const uint8_t chars[][5] = {
        {0x7E,0x11,0x11,0x11,0x7E}, {0x7F,0x49,0x49,0x49,0x36},
        {0x3E,0x41,0x41,0x41,0x22}, {0x7F,0x41,0x41,0x22,0x1C},
        {0x7F,0x49,0x49,0x49,0x41}, {0x7F,0x09,0x09,0x09,0x01},
        {0x3E,0x41,0x49,0x49,0x7A}, {0x7F,0x08,0x08,0x08,0x7F},
        {0x00,0x41,0x7F,0x41,0x00}, {0x20,0x40,0x41,0x3F,0x01},
        {0x7F,0x08,0x14,0x22,0x41}, {0x7F,0x40,0x40,0x40,0x40},
        {0x7F,0x02,0x0C,0x02,0x7F}, {0x7F,0x04,0x08,0x10,0x7F},
        {0x3E,0x41,0x41,0x41,0x3E}, {0x7F,0x09,0x09,0x09,0x06},
        {0x3E,0x41,0x51,0x21,0x5E}, {0x7F,0x09,0x19,0x29,0x46},
        {0x46,0x49,0x49,0x49,0x31}, {0x01,0x01,0x7F,0x01,0x01},
        {0x3F,0x40,0x40,0x40,0x3F}, {0x1F,0x20,0x40,0x20,0x1F},
        {0x3F,0x40,0x38,0x40,0x3F}, {0x63,0x14,0x08,0x14,0x63},
        {0x07,0x08,0x70,0x08,0x07}, {0x61,0x51,0x49,0x45,0x43},
        {0x3E,0x45,0x49,0x51,0x3E}, {0x00,0x42,0x7F,0x40,0x00},
        {0x62,0x51,0x49,0x49,0x46}, {0x22,0x41,0x49,0x49,0x36},
        {0x18,0x14,0x12,0x7F,0x10}, {0x2F,0x49,0x49,0x49,0x31},
        {0x3E,0x49,0x49,0x49,0x32}, {0x01,0x71,0x09,0x05,0x03},
        {0x36,0x49,0x49,0x49,0x36}, {0x26,0x49,0x49,0x49,0x3E}
    };
    c = (char)toupper((unsigned char)c);
    if (c >= 'A' && c <= 'Z') return chars[c - 'A'];
    if (c >= '0' && c <= '9') return chars[26 + c - '0'];
    return blank;
}

static void draw_text(int x, int y, const char *str, int scale, uint16_t color)
{
    for (; *str; ++str, x += 6 * scale) {
        const uint8_t *g = glyph(*str);
        for (int col = 0; col < 5; ++col)
            for (int row = 0; row < 7; ++row)
                if (g[col] & (1U << row))
                    fill_rect(x + col * scale, y + row * scale, scale, scale, color);
    }
}

static void render_home(void)
{
    const uint16_t bg = rgb565(8, 10, 18);
    const uint16_t panel = rgb565(22, 25, 39);
    const uint16_t line = rgb565(66, 69, 91);
    const uint16_t white = rgb565(239, 240, 248);
    const uint16_t muted = rgb565(155, 161, 184);
    const uint16_t accent = rgb565(196, 164, 255);

    fill_rect(0, 0, SCREEN_W, SCREEN_H, bg);
    fill_rect(12, 10, 296, 40, panel);
    fill_rect(12, 10, 3, 40, accent);
    draw_text(25, 18, "dotch1r", 2, white);
    draw_text(230, 23, "READY", 1, accent);

    fill_rect(12, 60, 142, 94, panel);
    fill_rect(166, 60, 142, 94, panel);
    fill_rect(12, 60, 142, 1, line);
    fill_rect(166, 60, 142, 1, line);
    draw_text(24, 74, "LIQUID", 1, accent);
    draw_text(24, 88, "GLASS", 1, white);
    draw_text(24, 125, "SYSTEM UI", 1, muted);
    draw_text(178, 74, "T EMBED", 1, accent);
    draw_text(178, 88, "CC1101+", 1, white);
    draw_text(178, 125, "STAGE 1", 1, muted);
    draw_text(14, 160, "SERIAL: HELP FOR COMMANDS", 1, muted);
}

static esp_err_t display_init(void)
{
    gpio_config_t bl_cfg = {
        .pin_bit_mask = 1ULL << DOTCH1R_PIN_DISPLAY_BL,
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE
    };
    ESP_RETURN_ON_ERROR(gpio_config(&bl_cfg), TAG, "backlight GPIO config failed");

    spi_bus_config_t bus_cfg = {
        .sclk_io_num = DOTCH1R_PIN_DISPLAY_SCLK,
        .mosi_io_num = DOTCH1R_PIN_DISPLAY_MOSI,
        .miso_io_num = -1,
        .quadwp_io_num = -1,
        .quadhd_io_num = -1,
        .max_transfer_sz = LCD_BUF_SIZE * sizeof(uint16_t) + 8
    };
    ESP_RETURN_ON_ERROR(spi_bus_initialize(LCD_HOST, &bus_cfg, SPI_DMA_CH_AUTO), TAG, "SPI bus init failed");

    esp_lcd_panel_io_handle_t io = NULL;
    esp_lcd_panel_io_spi_config_t io_cfg = {
        .dc_gpio_num = DOTCH1R_PIN_DISPLAY_DC,
        .cs_gpio_num = DOTCH1R_PIN_DISPLAY_CS,
        .pclk_hz = LCD_PIXEL_CLOCK_HZ,
        .lcd_cmd_bits = 8,
        .lcd_param_bits = 8,
        .spi_mode = 0,
        .trans_queue_depth = 10,
        .on_color_trans_done = NULL,
        .user_ctx = NULL,
        .flags = { .dc_as_cmd_phase = 0, .dc_low_on_data = 0, .octal_mode = 0, .quad_mode = 0 }
    };
    ESP_RETURN_ON_ERROR(esp_lcd_new_panel_io_spi((esp_lcd_spi_bus_handle_t)LCD_HOST, &io_cfg, &io), TAG, "LCD IO init failed");

    esp_lcd_panel_dev_config_t panel_cfg = {
        .reset_gpio_num = DOTCH1R_PIN_DISPLAY_RST,
        .rgb_ele_order = LCD_RGB_ELEMENT_ORDER_RGB,
        .bits_per_pixel = 16
    };
    ESP_RETURN_ON_ERROR(esp_lcd_new_panel_st7789(io, &panel_cfg, &s_panel), TAG, "ST7789 init failed");
    ESP_RETURN_ON_ERROR(esp_lcd_panel_reset(s_panel), TAG, "LCD reset failed");
    ESP_RETURN_ON_ERROR(esp_lcd_panel_init(s_panel), TAG, "LCD panel init failed");
    ESP_RETURN_ON_ERROR(esp_lcd_panel_invert_color(s_panel, true), TAG, "LCD invert config failed");

    /* T-Embed's 170x320 glass is used in landscape orientation. */
    ESP_RETURN_ON_ERROR(esp_lcd_panel_swap_xy(s_panel, true), TAG, "LCD rotation failed");
    ESP_RETURN_ON_ERROR(esp_lcd_panel_mirror(s_panel, false, true), TAG, "LCD mirror failed");
    ESP_RETURN_ON_ERROR(esp_lcd_panel_set_gap(s_panel, 0, 0), TAG, "LCD gap config failed");

    s_frame = heap_caps_malloc(LCD_BUF_SIZE * sizeof(uint16_t), MALLOC_CAP_DMA | MALLOC_CAP_INTERNAL);
    if (!s_frame) return ESP_ERR_NO_MEM;

    gpio_set_level(DOTCH1R_PIN_DISPLAY_BL, 1);
    render_home();
    ESP_RETURN_ON_ERROR(esp_lcd_panel_draw_bitmap(s_panel, 0, 0, SCREEN_W, SCREEN_H, s_frame), TAG, "LCD first frame failed");
    ESP_LOGI(TAG, "ST7789 display initialized");
    return ESP_OK;
}

static void log_system_info(void)
{
    esp_chip_info_t chip_info;
    uint32_t flash_size = 0;
    esp_chip_info(&chip_info);
    ESP_ERROR_CHECK(esp_flash_get_size(NULL, &flash_size));
    ESP_LOGI(TAG, "Project: dotch1r");
    ESP_LOGI(TAG, "Target: ESP32-S3 | cores: %d | revision: %d", chip_info.cores, chip_info.revision);
    ESP_LOGI(TAG, "Flash: %lu MB | free heap: %lu bytes",
             (unsigned long)(flash_size / (1024 * 1024)),
             (unsigned long)esp_get_free_heap_size());
}

static void serial_command_task(void *arg)
{
    char line[80];
    ESP_LOGI(TAG, "Serial console ready. Type 'help' for commands.");
    while (true) {
        if (!fgets(line, sizeof(line), stdin)) {
            vTaskDelay(pdMS_TO_TICKS(50));
            continue;
        }
        line[strcspn(line, "\r\n")] = 0;
        for (char *p = line; *p; ++p) *p = (char)tolower((unsigned char)*p);

        if (!strcmp(line, "reset") || !strcmp(line, "reboot")) {
            ESP_LOGW(TAG, "Restart requested from serial console.");
            fflush(stdout);
            vTaskDelay(pdMS_TO_TICKS(100));
            esp_restart();
        } else if (!strcmp(line, "help")) {
            printf("\n dotch1r serial commands\n  help   - show commands\n  status - system information\n  reset  - restart device\n  reboot - restart device\n  clear  - clear terminal\n\n");
        } else if (!strcmp(line, "status")) {
            log_system_info();
        } else if (!strcmp(line, "clear")) {
            printf("\033[2J\033[H");
        } else if (line[0] != '\0') {
            printf("Unknown command: %s (type help)\n", line);
        }
        fflush(stdout);
    }
}

void app_main(void)
{
    ESP_LOGI(TAG, "--------------------------------");
    ESP_LOGI(TAG, "          dotch1r");
    ESP_LOGI(TAG, "      Liquid Glass firmware");
    ESP_LOGI(TAG, "--------------------------------");
    log_system_info();

    esp_err_t display_err = display_init();
    if (display_err != ESP_OK) {
        ESP_LOGE(TAG, "Display init failed: %s", esp_err_to_name(display_err));
        ESP_LOGW(TAG, "Serial console remains available for diagnostics.");
    }

    xTaskCreate(serial_command_task, "serial_cmd", 4096, NULL, 5, NULL);
    ESP_LOGI(TAG, "Boot complete.");
}
