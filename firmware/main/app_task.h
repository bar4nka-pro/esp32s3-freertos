#ifndef APP_TASK_H
#define APP_TASK_H

#include <esp_err.h>
#include <freertos/FreeRTOS.h>
#include <freertos/queue.h>
#include "app_events.h"

esp_err_t app_task_start(QueueHandle_t queue);

#endif