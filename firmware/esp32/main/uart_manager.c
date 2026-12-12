
#include "uart_manager.h"
#include "driver/uart.h"
#include "freertos/FreeRTOS.h"
#include "esp_log.h"
#include "esp_check.h"

#define TAG "UARTManager"

#define UART_PORT UART_NUM_1
#define UART_TX_PIN 43
#define UART_RX_PIN 44
#define UART_BAUD_RATE 115200
#define UART_BUFFER_SIZE 1024

esp_err_t uart_manager_init(void) {
    const uart_config_t config = {
        .baud_rate = UART_BAUD_RATE,
        .data_bits = UART_DATA_8_BITS,
        .parity = UART_PARITY_DISABLE,
        .stop_bits = UART_STOP_BITS_1,
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
        .source_clk = UART_SCLK_DEFAULT
    };

    ESP_RETURN_ON_ERROR(
        uart_param_config(UART_PORT, &config),
        TAG,
        "UART configuration failed"
    );

    ESP_RETURN_ON_ERROR(
        uart_set_pin(
            UART_PORT,
            UART_TX_PIN,
            UART_RX_PIN,
            UART_PIN_NO_CHANGE,
            UART_PIN_NO_CHANGE
        ),
        TAG,
        "UART pin configuration failed"
    );

    ESP_RETURN_ON_ERROR(
        uart_driver_install(
            UART_PORT,
            UART_BUFFER_SIZE,
            0,
            0,
            NULL,
            0
        ),
        TAG,
        "UART driver installation failed"
    );

    ESP_LOGI(TAG, "UART initialized");
    ESP_LOGI(TAG, "Baud rate: %d", UART_BAUD_RATE);
    ESP_LOGI(TAG, "TX: %d RX: %d",
             UART_TX_PIN, UART_RX_PIN);

    return ESP_OK;
}

int uart_manager_send(
    const char* message,
    size_t length
) {
    return uart_write_bytes(
        UART_PORT,
        message,
        length
    );
}

int uart_manager_receive(
    uint8_t* buffer,
    size_t length,
    uint32_t timeout_ms
) {
    return uart_read_bytes(
        UART_PORT,
        buffer,
        length,
        pdMS_TO_TICKS(timeout_ms)
    );
}

esp_err_t uart_manager_deinit(void) {
    return uart_driver_delete(UART_PORT);
}
