#include "uart_protocol.h"

// ESP32 é o gateway/HMI: aceita frames do STM32 (fonte da verdade) e
// do próprio ID. Qualquer outro peer é encaminhado ao foreign_cb.
bool esp32_accept_peer(uint8_t from) {
    // ID do STM32 que alimenta este gateway. Configure conforme a estufa.
    const uint8_t stm32_id = 1;
    return (from == stm32_id);
}