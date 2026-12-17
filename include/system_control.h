#ifndef SYSTEM_CONTROL_H
#define SYSTEM_CONTROL_H

#include <Arduino.h> 

#include <stdio.h>             // Para o snprintf
#include "system_control.h"
#include "uart_protocol.h"     // Para uart_set_rx_callback
#include "greenhouse_instance.h"
#include "comm_wifi.h"         // Para initWiFi()
#include "comm_bt.h"           // Para initBLE() e forwardToBLE()
#include "mqtt_control.h"      // Para mqtt_begin()


void system_control_init();
static void on_uart_rx(uint8_t service, int32_t pid, const char* value);
#endif