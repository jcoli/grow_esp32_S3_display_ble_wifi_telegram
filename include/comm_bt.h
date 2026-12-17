#ifndef COMM_BT_H
#define COMM_BT_H

#include <Arduino.h>
#include <NimBLEDevice.h>

#include "defines.h"
#include "uart_protocol.h"



// UUIDs do serviço BLE 
#define SERVICE_UUID   "FF10"
#define RX_CHAR_UUID   "FF11"
#define TX_CHAR_UUID   "FF12"

// Variáveis globais do BLE
extern NimBLECharacteristic* pTxBleChar;
extern bool bt_connected;
extern bool bt_enabled;
extern String bt_name;


// Funções públicas
void initBLE();
bool isBLEConnected();
void handleBLELoop();
void bleActivity();
void forwardToBLE(const String& msg);   
void forwardToBLE(const char* msg);     
void ble_send_raw_notification(const char* msg); 

#endif