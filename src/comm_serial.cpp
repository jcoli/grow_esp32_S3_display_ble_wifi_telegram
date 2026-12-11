/**
Version: 0c
Tecnocoli - 02/2026
jcoli - Jeferson Coli - jcoli@tecnocoli.com.br
ESP32 - Grown
**/
// comm_serial.cpp
#include "comm_serial.h"

void forwardToSTM32(const char* data, size_t len) {
  ESP_SERIAL.write(data, len);
  ESP_SERIAL.flush();
  Serial.print("STM32->Msg enviada: ");
  // Serial.println(data);
  
}

void forwardToBLE(const String& msg) {
  // Serial.print("BLE->Msg enviada: ");
  // Serial.println(msg);
  if (pTxBleChar) {
    // Serial.println("BLE->Msg  ");
    pTxBleChar->setValue(msg);
    pTxBleChar->notify();
  }
}

void initSerial() {
  ESP_SERIAL.begin(BAUD_RATE, SERIAL_8N1, RX_PIN, TX_PIN);
}

void handleSerialLoop() {
  while (ESP_SERIAL.available()) {
    char c = ESP_SERIAL.read();
    line2 += c;
    if (c == '#') {
      if (line2.endsWith(",#")) {
        // forwardToBLE(line2);
        on_ser_comm(line2);
        // Serial.print("BLE->Msg........: ");
        // Serial.println(line2);

      }
      line2 = "";
    }
    if (line2.length() > 255) line2 = "";
  }
}