#ifndef UART_HAL_H
#define UART_HAL_H

#include <stdint.h>

// ============================================================================
// Interface da UART de baixo nivel. Implementada por plataforma:
//   - STM32: uart_hal_stm32.cpp
//   - ESP32: uart_hal_esp32.cpp
//
// O protocolo (uart_protocol.cpp) nunca toca em registrador/LL direto;
// chama apenas estas tres funcoes.
// ============================================================================

// Inicializa o periferico UART e arma a recepcao.
void uart_hal_init(void);

// Drena o buffer RX do periferico e alimenta o ring do protocolo.
// Chamado por uart_protocol_poll() no inicio do loop principal.
void uart_hal_rx_pump(void);

// Envia os bytes pendentes do ring de TX do protocolo.
// Chamado por uart_protocol.cpp apos enfileirar um frame.
void uart_hal_tx_kick(void);

#endif // UART_HAL_H