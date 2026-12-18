#ifndef MAIN_H
#define MAIN_H

#include <Arduino.h>
#include <NimBLEDevice.h>

// Módulos de Comunicação (Descomente conforme for testando)
#include <Arduino.h>
#include "main.h"
#include "display.h"
#include "comm_wifi.h"
#include "comm_bt.h"
#include "mqtt_control.h"
#include "greenhouse_instance.h"
#include "uart_protocol.h"
#include "system_control.h"
#include "eez_vars.h"
#include "greenhouse_storage_null.h"
#include "greenhouse.h"
#include "uart_hal_esp32.h"   // puxa uart_hal.h tambem
#include "uart_protocol.h"
#include "esp32_accept_peer.h"
#include "greenhouse_storage_null.h"
#include "esp32_command_dispatcher.h"




#endif // MAIN_H