#ifndef MAIN_H
#define MAIN_H

#include <Arduino.h>
#include <NimBLEDevice.h>

// Módulos de Comunicação (Descomente conforme for testando)
#include "comm_serial.h"   // Comunicação com STM32
#include "comm_wifi.h"
#include "comm_bt.h"
#include "comm_stm32.h"
#include "mqtt_control.h"
#include "display.h"
#include "comm_telegram.h"

// Núcleo do Sistema
#include "variables.h"     // Suas variáveis globais (temp_int, fan1_on, etc.)
#include "defines.h"       // Constantes e defines (TIMER_UPDATE, etc.)
#include "tools.h"         // Funções auxiliares

// Interface
#include "display.h"

// Declarações externas necessárias
extern NimBLECharacteristic* pTxBleChar;
// extern GreenhouseData current_data; // Definido no main.cpp

// Protótipos de funções
// void initSystem();
void updateSystemState();

// Protótipos dos módulos (ajuste conforme seus arquivos .h reais)
void initSerial();
void handleSerialLoop();

// void initWiFi();
// void handleWiFiLoop();
// void initBLE();
// void handleBLELoop();
// void mqtt_begin();
// void handleMQTTLoop();

#endif // MAIN_H