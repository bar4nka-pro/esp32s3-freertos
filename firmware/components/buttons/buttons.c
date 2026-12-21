#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <esp_log.h>
#include <esp_err.h>
#include <driver/gpio.h>
#include <stdint.h>
#include "buttons.h"

// button pin
static const gpio_num_t BUTTON_PIN = GPIO_NUM_0;

static const uint32_t BUTTON_TASK_STACK = 3072;
static const UBaseType_t BUTTON_TASK_PRIO = 10;
static const BaseType_t BUTTON_TASK_CORE = 1;

static const char *TAG = "BUTTONS";

static void button_task(void *param)
{
    for (;;) {
        int button_state = gpio_get_level(BUTTON_PIN);
        ESP_LOGI(TAG, "Button level (0/1): %d", button_state);
        vTaskDelay(pdMS_TO_TICKS(100));
    }
}

esp_err_t buttons_start()
{
    // BUTTON CONFIGURATIO / START
    gpio_config_t cfg = {
        .pin_bit_mask = 1ULL << BUTTON_PIN,
        .mode         = GPIO_MODE_INPUT,
        .pull_up_en   = GPIO_PULLUP_ENABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type    = GPIO_INTR_DISABLE
    };
    ESP_LOGI(TAG, "Configuring button");
    esp_err_t err = gpio_config(&cfg);
    if (err != ESP_OK){
        ESP_LOGE(TAG, "Failed to configure button, err: %s", esp_err_to_name(err));
        return err;
    }
    ESP_LOGI(TAG, "Button configured");

    // TASK CREATION / START
    BaseType_t ok = xTaskCreatePinnedToCore(
        button_task,      // what to run
        "ButtonTask",         // name for debugging, up to 16 chars
        BUTTON_TASK_STACK,                 // in BYTES on ESP-IDF
        NULL,                 // passed as void *arg
        BUTTON_TASK_PRIO,                   // higher number = more important
        NULL,                 // NULL if we never need to touch the task later
        BUTTON_TASK_CORE                     // CORE 0 or 1
    );

    if (ok != pdPASS){
        ESP_LOGE(TAG, "Failed to create button task");
        return ESP_ERR_NO_MEM;
    }
    ESP_LOGI(TAG, "Button task created");

    return ESP_OK;
}