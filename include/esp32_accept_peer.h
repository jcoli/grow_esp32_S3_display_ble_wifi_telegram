#ifndef ESP32_ACCEPT_PEER_H
#define ESP32_ACCEPT_PEER_H

#include <stdint.h>

// O ESP32 é o gateway/HMI. Aceita frames do STM32 (fonte da verdade)
// e do próprio gateway. Qualquer outro peer cai no foreign_cb.
bool esp32_accept_peer(uint8_t from);

#endif // ESP32_ACCEPT_PEER_H