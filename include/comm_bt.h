/**
Version: 0a
Tecnocoli - 04/2024
jcoli - Jeferson Coli - jcoli@teccnocoli.com.br
espwroom32 - Grown
**/

// comm_bt.h
#ifndef COMM_BT_H
#define COMM_BT_H

#include <Arduino.h>
#include <NimBLEDevice.h>
#include "comm_serial.h" // para repassar dados
#include "tools.h"

#define SERVICE_UUID "FF10"
#define RX_CHAR_UUID "FF11" 
#define TX_CHAR_UUID "FF12" 


extern bool bt_connected;
extern bool bt_enabled;
//extern bool mqtt_connected;
extern bool wifi_connected; 
extern String bt_name;



extern NimBLECharacteristic* pTxBleChar;

void initBLE();
void handleBLELoop();
void restartBLE();
bool isBLEConnected();
void bleActivity();

#endif