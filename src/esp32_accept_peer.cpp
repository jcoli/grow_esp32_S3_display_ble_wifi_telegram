#include "esp32_accept_peer.h"

// Ajuste conforme a estufa: STM32_ID é o GH_LOCAL_ID configurado no firmware do STM32.
#ifndef STM32_GH_ID
#define STM32_GH_ID 1
#endif

bool esp32_accept_peer(uint8_t from) {
    return (from == STM32_GH_ID);
}