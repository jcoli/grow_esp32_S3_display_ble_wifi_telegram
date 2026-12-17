#ifndef UART_PROTOCOL_H
#define UART_PROTOCOL_H

#include <Arduino.h>
#include <stdint.h>
#include <time.h>
#include <sys/time.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

#include "system_control.h"
#include "uart_protocol.h"
#include "greenhouse_instance.h"
#include "comm_wifi.h"
#include "comm_bt.h"
#include "mqtt_control.h"




#include <NimBLEDevice.h>

// --- Configuração (ajuste os pinos conforme seu hardware) ---
#ifndef UART_PORT_NUM
#define UART_PORT_NUM  2
#endif
#ifndef UART_TX_PIN
#define UART_TX_PIN    17
#endif
#ifndef UART_RX_PIN
#define UART_RX_PIN    16
#endif
#define UART_BAUD        115200
#define UART_RX_BUF_SIZE 512
#define UART_TX_BUF_SIZE 256

// --- Callback para recepção de comandos ---
typedef void (*UartRxCallback)(uint8_t service, int32_t pid, const char* value);
void uart_set_rx_callback(UartRxCallback cb);

// --- Ciclo de vida ---
void uart_protocol_init();
void uart_protocol_loop();

// --- Comandos ESP32 -> STM32 ---
void uart_send_int   (uint8_t service, int32_t pid, int32_t value);
void uart_send_float (uint8_t service, int32_t pid, float   value);
void uart_send_string(uint8_t service, int32_t pid, const char* value);
void uart_send_datetime(const char* datetime_str);
void uart_send_raw(const char* raw_msg);
void uart_send_ack_alarms(); 

#endif // UART_PROTOCOL_H