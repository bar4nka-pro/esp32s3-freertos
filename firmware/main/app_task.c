#include <esp_log.h>
#include <freertos/idf_additions.h>
#include <freertos/projdefs.h>
#include <freertos/task.h>
#include <stdint.h>
#include <inttypes.h>
#include <freertos/timers.h>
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
    uint32_t counter = 0;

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
            case EV_TICK:
                counter++;
                ESP_LOGI(TAG, "Tick, %" PRIu32 " seconds passed since starting.", counter);
                break;
            default:
                ESP_LOGE(TAG, "Unknown event");
                break;
        }
    }
}


// TICK CALLBACK 
static void tick_cb(TimerHandle_t timer)
{
    QueueHandle_t queue = pvTimerGetTimerID(timer);
    struct event ev = {
        .type = EV_TICK
    };
    if (xQueueSend(queue, &ev, 0) != pdTRUE)
        {
            ESP_LOGW(TAG, "Event drop: TICK dropped");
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

    // main tick timer init
    TimerHandle_t timer = xTimerCreate(
        "timer",
        pdMS_TO_TICKS(1000),
        pdTRUE,
        queue,
        tick_cb
    );
    if (timer == NULL){
        return ESP_ERR_NO_MEM;
    }
    if (xTimerStart(timer, 0) != pdPASS){
        xTimerDelete(timer, 0);
        return ESP_ERR_NO_MEM;
    }

    return ESP_OK;
}