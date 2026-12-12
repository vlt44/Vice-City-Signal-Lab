
#ifndef UART_MANAGER_H
#define UART_MANAGER_H

#include <stddef.h>
#include <stdint.h>
#include "esp_err.h"

esp_err_t uart_manager_init(void);

int uart_manager_send(
    const char* message,
    size_t length
);

int uart_manager_receive(
    uint8_t* buffer,
    size_t length,
    uint32_t timeout_ms
);

esp_err_t uart_manager_deinit(void);

#endif
