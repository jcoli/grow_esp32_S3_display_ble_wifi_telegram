#ifndef UART_PROTOCOL_H
#define UART_PROTOCOL_H

#include <stdint.h>
#include <stdbool.h>
#include "greenhouse.h"

// ===================== Configuração =====================
#define UART_RX_BUFFER_SIZE   256
#define UART_TX_BUFFER_SIZE   256
#define UART_MAX_FRAME_LEN    64

// Identificador deste nó na rede multi-estufa / CAN.
// STM32: ID da estufa (ex.: 1, 2, ...).
// ESP32: ID do gateway/HMI (ex.: 0 ou 250).
#ifndef GH_LOCAL_ID
#define GH_LOCAL_ID 1
#endif

// Broadcast: frames com from == GH_BROADCAST_ID são aplicados em todos os nós.
#define GH_BROADCAST_ID 0xFF

// ===================== Callbacks (injetados no main de cada plataforma) =====================

// Política de aceitação: retorna true se o frame com este <from> deve
// atualizar o gh local. STM32: nullptr (só local + broadcast).
// ESP32: aceita frames do STM32 (e do próprio gateway).
typedef bool (*uart_accept_peer_cb_t)(uint8_t from);

// Frame de peer não aceito localmente (outra estufa na rede CAN, etc.).
// STM32: encaminha para roteador CAN.
// ESP32: publica no MQTT como dado remoto (opcional).
typedef bool (*uart_foreign_frame_cb_t)(uint8_t from, uint8_t service,
                                         uint16_t pid, const char* value_str);

// Dispatcher de comandos: chamado APÓS gh.setValueByServicePID(), quando
// o frame é aceito localmente. É aqui que o STM32 dispara fan_1_control(),
// light_control(), etc. No ESP32 pode ser nullptr (só atualiza UI).
typedef void (*uart_command_cb_t)(uint8_t service, uint16_t pid,
                                   const char* value_str);

void uart_protocol_set_accept_peer_callback(uart_accept_peer_cb_t cb);
void uart_protocol_set_foreign_callback(uart_foreign_frame_cb_t cb);
void uart_protocol_set_command_callback(uart_command_cb_t cb);

// ===================== Ciclo de vida =====================
void uart_protocol_init(void);   // chama uart_hal_init() internamente
void uart_protocol_poll(void);   // não bloqueante; chamar no loop principal

// ===================== Envio =====================
bool uart_send_value(uint8_t from, uint8_t service, uint16_t pid,
                     const char* value_str);
bool uart_send_local(uint8_t service, uint16_t pid, const char* value_str);

// ===================== Entradas ISR =====================
void uart_protocol_rx_byte_isr(uint8_t byte);
int  uart_protocol_tx_next_byte_isr(void);

#endif // UART_PROTOCOL_H