idf_component_register(
    SRCS
        "main.c"
        "uart_manager.c"
    INCLUDE_DIRS "."
    PRIV_REQUIRES esp_driver_uart
)