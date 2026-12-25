#include <esp_log.h>
#include <freertos/idf_additions.h>
#include <freertos/projdefs.h>
#include <freertos/task.h>
#include "app_task.h"
#include "esp_err.h"
#include "app_events.h"

static const char *TAG = "MAIN_QUEUE";

static const uint32_t MAIN_TASK_STACK = 4096;
static const UBaseType_t MAIN_TASK_PRIO = 8;
static const BaseType_t MAIN_TASK_CORE = 1;

// MAIN TASK ITSELF
static void app_task(void *arg)
{
    QueueHandle_t queue = arg;
    struct event ev;

    for(;;){
        
        if (xQueueReceive(queue, &ev, portMAX_DELAY) != pdTRUE) {
            continue;
        }
        
        switch(ev.type) {
            case EV_BUTTON_CLICK:
                ESP_LOGI(TAG, "Button click");
                break;
            case EV_BUTTON_LONGPRESS:
                ESP_LOGI(TAG, "Button longpress");
                break;
            default:
                ESP_LOGE(TAG, "Unknown event");
                break;
        }
    }
}

// MAIN TASK INIT
esp_err_t app_task_start(QueueHandle_t queue)
{
    BaseType_t ok = xTaskCreatePinnedToCore(
        app_task,      // what to run
        "MainTask",         // name for debugging, up to 16 chars
        MAIN_TASK_STACK,                 // in BYTES on ESP-IDF
        queue,                 // passed as void *arg
        MAIN_TASK_PRIO,                   // higher number = more important
        NULL,                 // NULL if we never need to touch the task later
        MAIN_TASK_CORE                     // CORE 0 or 1
    );

    if (ok == pdPASS) {
        ESP_LOGI(TAG, "Main task started");
    } else {
        return ESP_ERR_NO_MEM;
    }
    return ESP_OK;
}
