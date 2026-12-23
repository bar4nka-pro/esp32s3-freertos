#include <inttypes.h>
#include <esp_chip_info.h>
#include <esp_flash.h>
#include <esp_log.h>
#include <esp_err.h>
#include <sdkconfig.h>
#include <esp_heap_caps.h>
#include "buttons.h"


static const char *TAG = "MAIN"; 

static void print_chip_info(void)
{
    esp_chip_info_t chip_info;
    esp_chip_info(&chip_info);

    ESP_LOGI(TAG, "This is %s chip with %d CPU core(s)", CONFIG_IDF_TARGET, chip_info.cores);

    unsigned int major_rev = chip_info.revision / 100;
    unsigned int minor_rev = chip_info.revision % 100;
    ESP_LOGI(TAG, "silicon revision v%u.%u", major_rev, minor_rev);

}

static void print_flash_info(void)
{
    uint32_t flash_size;
    esp_err_t err = esp_flash_get_size(NULL, &flash_size);
    if(err != ESP_OK) {
        ESP_LOGE(TAG, "Get flash size failed: %s", esp_err_to_name(err));
    }
    else 
    {
        ESP_LOGI(TAG, "Flash size: %" PRIu32 " MB", flash_size/(uint32_t)(1024 * 1024));
    }
}

static void print_heap_info(void)
{
    size_t internal_heap = heap_caps_get_free_size(MALLOC_CAP_INTERNAL);
    size_t external_heap = heap_caps_get_free_size(MALLOC_CAP_SPIRAM);

    ESP_LOGI(TAG, "internal RAM free: %zu bytes", internal_heap);
    ESP_LOGI(TAG, "PSRAM free: %zu bytes", external_heap);
}

void app_main(void)
{
    // startup logging
    ESP_LOGI(TAG, "Hello world!");
    print_chip_info();
    print_flash_info();
    print_heap_info();
    
    esp_err_t err = buttons_start();
    if (err != ESP_OK){
        ESP_LOGE(TAG, "Button start failed: %s", esp_err_to_name(err));
    }
}