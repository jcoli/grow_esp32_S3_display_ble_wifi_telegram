#include "uart_hal.h"
#include "uart_protocol.h"
#include "driver/uart.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#define UART_PORT_NUM    UART_NUM_1
#define UART_TX_PIN      17
#define UART_RX_PIN      18
#define UART_BAUD        115200

static void uart_rx_task(void* arg) {
    uint8_t buf[64];
    while (1) {
        int n = uart_read_bytes(UART_PORT_NUM, buf, sizeof(buf),
                                pdMS_TO_TICKS(20));
        for (int i = 0; i < n; i++) {
            uart_protocol_rx_byte_isr(buf[i]);
        }
    }
}

void uart_hal_init(void) {
    uart_config_t cfg = {
        .baud_rate = UART_BAUD,
        .data_bits = UART_DATA_8_BITS,
        .parity    = UART_PARITY_DISABLE,
        .stop_bits = UART_STOP_BITS_1,
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
        .source_clk = UART_SCLK_DEFAULT,
    };
    uart_driver_install(UART_PORT_NUM, 512, 512, 0, NULL, 0);
    uart_param_config(UART_PORT_NUM, &cfg);
    uart_set_pin(UART_PORT_NUM, UART_TX_PIN, UART_RX_PIN,
                 UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE);

    xTaskCreate(uart_rx_task, "uart_rx", 4096, NULL, 5, NULL);
}

void uart_hal_tx_kick(void) {
    // Envia tudo o que estiver no ring de TX (bloqueante apenas no
    // esvaziamento do buffer; no ESP32 o volume é pequeno e o FreeRTOS
    // dá conta sem travar o loop de UI).
    int b;
    while ((b = uart_protocol_tx_next_byte_isr()) >= 0) {
        uint8_t byte = (uint8_t)b;
        uart_write_bytes(UART_PORT_NUM, (const char*)&byte, 1);
    }
}