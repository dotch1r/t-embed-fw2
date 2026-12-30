#include <stdio.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_chip_info.h"
#include "esp_log.h"
#include "esp_system.h"
#include "esp_flash.h"

#include "board_pins.h"

static const char *TAG = "dotch1r";

typedef enum {
    MENU_HOME = 0,
    MENU_DIAGNOSTICS,
    MENU_WIFI_STATUS,
    MENU_BLE_STATUS,
    MENU_RADIO_STATUS,
    MENU_NFC_INFO,
    MENU_STORAGE,
    MENU_GAMES,
    MENU_SETTINGS,
    MENU_COUNT
} menu_id_t;

typedef struct {
    menu_id_t id;
    const char *label;
    const char *subtitle;
} menu_item_t;

static const menu_item_t menu_items[] = {
    { MENU_HOME,        "Home",        "Your device at a glance" },
    { MENU_DIAGNOSTICS, "Diagnostics", "Board and system status" },
    { MENU_WIFI_STATUS, "Wi-Fi",       "Connection and signal info" },
    { MENU_BLE_STATUS,  "Bluetooth",   "Nearby device visibility" },
    { MENU_RADIO_STATUS,"Radio Lab",   "Receive-only learning tools" },
    { MENU_NFC_INFO,    "NFC",         "Read public tag metadata" },
    { MENU_STORAGE,     "Files",       "Browse local storage" },
    { MENU_GAMES,       "Arcade",      "Small offline games" },
    { MENU_SETTINGS,    "Settings",    "Personalize dotch1r" },
};

static void log_system_info(void)
{
    esp_chip_info_t chip_info;
    uint32_t flash_size = 0;

    esp_chip_info(&chip_info);
    ESP_ERROR_CHECK(esp_flash_get_size(NULL, &flash_size));

    ESP_LOGI(TAG, "Project: dotch1r");
    ESP_LOGI(TAG, "Target: ESP32-S3");
    ESP_LOGI(TAG, "CPU cores: %d", chip_info.cores);
    ESP_LOGI(TAG, "Revision: %d", chip_info.revision);
    ESP_LOGI(TAG, "Flash: %lu MB", (unsigned long)(flash_size / (1024 * 1024)));
    ESP_LOGI(TAG, "Free heap: %lu bytes", (unsigned long)esp_get_free_heap_size());
    ESP_LOGI(TAG, "Menu entries: %u", (unsigned)(sizeof(menu_items) / sizeof(menu_items[0])));
}

void app_main(void)
{
    ESP_LOGI(TAG, "--------------------------------");
    ESP_LOGI(TAG, "          dotch1r");
    ESP_LOGI(TAG, "      Liquid Glass firmware");
    ESP_LOGI(TAG, "--------------------------------");

    log_system_info();

    ESP_LOGI(TAG, "Stage 0 boot complete.");
    ESP_LOGI(TAG, "Display and input drivers are intentionally isolated for board validation.");
    ESP_LOGW(TAG, "GPIO4 and GPIO40 have documented pin-function overlaps; verify PCB revision before enabling them.");

    while (true) {
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}
