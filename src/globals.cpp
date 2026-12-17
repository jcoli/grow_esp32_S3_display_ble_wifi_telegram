// src/globals.cpp
#include <Arduino.h>

// ============================================================
// ESTADOS DE REDE DO ESP32
// ============================================================
bool wifi_connected = false;
bool wifi_enabled   = false;
bool bt_connected   = false;
bool bt_enabled     = false;
bool ha_connected   = false;
bool ha_enabled     = false;

// ============================================================
// CONFIGURAÇÕES DE DISPOSITIVO
// ============================================================
String bt_name        = "";
String ha_device_name = "";
String manufacturer   = "Tecnocoli";
String model          = "Grow ESP32";
byte   mac[6]         = {0, 0, 0, 0, 0, 0};

// ============================================================
// TIMERS DE LOOP
// ============================================================
unsigned long loopDelay_mqtt      = 0;
unsigned long loopDelay_send_mqtt = 0;