#include "esp_log.h"
#include "esp_err.h"
#include "uart_manager.h"

#define TAG "SignalLab"

void app_main(void) {
    ESP_LOGI(TAG, "VICE CITY SIGNAL LAB");
    ESP_LOGI(TAG, "Initializing ESP32-S2");

    ESP_ERROR_CHECK(uart_manager_init());

    ESP_LOGI(TAG, "Diagnostic firmware ready");
}
