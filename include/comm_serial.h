// comm_serial.h
#ifndef COMM_SERIAL_H
#define COMM_SERIAL_H

#include <Arduino.h>
#include "comm_stm32.h"
#include "comm_bt.h"
#include "tools.h"
#include "defines.h"

#define BAUD_RATE 115200
#define RX_PIN 16
#define TX_PIN 17

extern String line2; 
extern bool string2Complete;

void initSerial();
void handleSerialLoop();
void forwardToSTM32(const char* data, size_t len);
void forwardToBLE(const String& msg);

#endif