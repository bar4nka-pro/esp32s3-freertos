idf_component_register(SRCS "app_task.c" "main.c"
                       PRIV_REQUIRES spi_flash esp_psram buttons app_events
                       INCLUDE_DIRS "")
