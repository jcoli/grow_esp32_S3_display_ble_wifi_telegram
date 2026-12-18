#ifndef UART_HAL_ESP32_H
#define UART_HAL_ESP32_H

#include "uart_hal.h"
#include "uart_protocol.h"
#include "driver/uart.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "defines.h"

// ============================================================================
// O uart_hal_esp32.cpp implementa a interface uart_hal.h para o ESP32-S3.
//
// Este header existe para manter o padrao "um .cpp, um .h com o mesmo nome"
// e como ponto de extensao para futuras constantes ESP32-especificas.
//
// Configuracao de porta UART, pinos e baud fica no .cpp, ajustavel via
// build_flags (UART_ESP32_PORT_NUM, UART_ESP32_TX_PIN, UART_ESP32_RX_PIN,
// UART_ESP32_BAUD). Ajuste esses macros no platformio.ini conforme a fiacao
// real da sua placa.
// ============================================================================

#endif // UART_HAL_ESP32_H