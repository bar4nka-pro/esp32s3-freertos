#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <esp_log.h>
#include <esp_err.h>
#include <driver/gpio.h>
#include <stdint.h>
#include "buttons.h"
#include "button_fsm.h"
#include "freertos/idf_additions.h"
#include "portmacro.h"
#include "app_events.h"

// time constants in ms
static const uint8_t debounce_time = 50;
static const uint16_t long_press_time = 1000;
static const uint8_t polling_rate = 10;

// button pin
static const gpio_num_t BUTTON_PIN = GPIO_NUM_0;

static const uint32_t BUTTON_TASK_STACK = 3072;
static const UBaseType_t BUTTON_TASK_PRIO = 10;
static const BaseType_t BUTTON_TASK_CORE = 1;

static const char *TAG = "BUTTONS";


static void button_task(void *arg) // button level / state / debounce task
{
    QueueHandle_t queue = (QueueHandle_t)arg;
    button_fsm_t fsm;
    button_fsm_init(&fsm, debounce_time, long_press_time);
    for (;;) {
        int level = gpio_get_level(BUTTON_PIN);
        bool pressed = (level == 0);
        uint32_t now_ms = xTaskGetTickCount() * portTICK_PERIOD_MS;

        // event handler
        button_event_t event = button_fsm_update(&fsm, pressed, now_ms);
        switch (event) 
        {
            case BUTTON_EVT_NONE:
                break;

            case BUTTON_EVT_CLICKED: {
                struct event ev = {
                    .type = EV_BUTTON_CLICK};
                if (xQueueSend(queue, &ev, 0) != pdTRUE)
                {
                    ESP_LOGW(TAG, "Event drop: Button clicked!");
                }
                break;
                }

            case BUTTON_EVT_LONG_PRESSED: {
                struct event ev = {
                    .type = EV_BUTTON_LONGPRESS};
                if (xQueueSend(queue, &ev, 0) != pdTRUE)
                {
                    ESP_LOGW(TAG, "Event drop: Long button clicked!");
                }
                break;
            }
        }
        vTaskDelay(pdMS_TO_TICKS(polling_rate));
    }
}


esp_err_t buttons_start(QueueHandle_t queue) // button init
{
    // BUTTON CONFIGURATIO / START
    if (queue == NULL){
        return ESP_ERR_INVALID_ARG;
    }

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
        queue,                 // passed as void *arg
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