#ifndef BUTTONS_H
#define BUTTONS_H

#include "esp_err.h"
#include "freertos/idf_additions.h"
#include <freertos/FreeRTOS.h>
#include <freertos/queue.h>

esp_err_t buttons_start(QueueHandle_t queue);

#endif