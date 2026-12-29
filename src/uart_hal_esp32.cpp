#include "uart_hal_esp32.h"

// ============================================================================
// HAL da UART sobre o driver ESP-IDF (UART1).
// Ajuste PORT/PINOS conforme a fiacao real do ESP32-S3.
// ============================================================================
#define UART_PORT_NUM    UART_NUM_2
#define UART_TX_PIN      TXp2
#define UART_RX_PIN      RXp2
#define UART_BAUD        115200

static bool _uart_started = false;

void uart_hal_init(void) {
    Serial.println("uart_hal_init");
    if (_uart_started) return;
    uart_config_t cfg = {
        .baud_rate = UART_BAUD,
        .data_bits = UART_DATA_8_BITS,
        .parity    = UART_PARITY_DISABLE,
        .stop_bits = UART_STOP_BITS_1,
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
        .source_clk = UART_SCLK_DEFAULT,
    };
    
    uart_param_config(UART_PORT_NUM, &cfg);
    uart_set_pin(UART_PORT_NUM, UART_TX_PIN, UART_RX_PIN,
                 UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE);
    uart_driver_install(UART_PORT_NUM, 512, 512, 0, NULL, 0);
    _uart_started = true;
}

// Chamado por uart_protocol_poll() — drena o RX do driver ESP-IDF
// e empurra os bytes para o ring do protocolo. Timeout 0 = não bloqueante.
void uart_hal_rx_pump(void) {
    if (!_uart_started) return;
    uint8_t buf[64];
    int n = uart_read_bytes(UART_PORT_NUM, buf, sizeof(buf), 0);
    // if (n > 0) Serial.printf("[rx] %d bytes\n", n);   // <-- so para diagnostico
    for (int i = 0; i < n; i++) {
        uart_protocol_rx_byte_isr(buf[i]);
    }
}

// Envia tudo o que estiver no ring de TX do protocolo.
void uart_hal_tx_kick(void) {
    if (!_uart_started) return;
    int b;
    while ((b = uart_protocol_tx_next_byte_isr()) >= 0) {
        uint8_t byte = (uint8_t)b;
        uart_write_bytes(UART_PORT_NUM, (const char*)&byte, 1);
    }
}