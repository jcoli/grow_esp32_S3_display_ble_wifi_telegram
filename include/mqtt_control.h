/**
Version: 0d
Tecnocoli - 02/2026
jcoli - Jeferson Coli - jcoli@tecnocoli.com.br
ESP32 - Grown - Single Source of Truth
**/

#ifndef __MQTT_CONTROL_H__
#define __MQTT_CONTROL_H__

#include <Arduino.h>
#include <ArduinoHA.h> 
#include <WiFi.h>

#include "greenhouse_instance.h"
#include "uart_protocol.h" // 

#include "defines.h" 


#include "comm_bt.h"


// --- Funções principais ---
void mqtt_begin();
void mqtt_loop();
void mqtt_update();
bool mqttInit();
void sendHaStatus(bool connected);
void handleMQTTLoop();
void printValues();
void mqtt_stop();

// --- Callbacks HASwitch ---
void on_fan1(bool state, HASwitch* sender);
void on_fan2(bool state, HASwitch* sender);
void on_fan3(bool state, HASwitch* sender);
void on_light1(bool state, HASwitch* sender);
void on_light2(bool state, HASwitch* sender);
void on_pump_irr(bool state, HASwitch* sender);
void on_hum_1(bool state, HASwitch* sender);
void on_hum_2(bool state, HASwitch* sender);
void on_dehum_1(bool state, HASwitch* sender);
void on_dehum_2(bool state, HASwitch* sender); 
void on_irrig_1(bool state, HASwitch* sender);
void on_irrig_2(bool state, HASwitch* sender);
void on_relay1(bool state, HASwitch* sender);
void on_relay2(bool state, HASwitch* sender);
void on_relay3(bool state, HASwitch* sender);
void on_relay4(bool state, HASwitch* sender);
void on_relay5(bool state, HASwitch* sender);
void on_relay6(bool state, HASwitch* sender);

// --- Callbacks HANumber (Sliders PWM) ---
void on_fan1_slider(HANumeric number, HANumber* sender);
void on_fan2_slider(HANumeric number, HANumber* sender);
void on_fan3_slider(HANumeric number, HANumber* sender);
void on_light1_slider(HANumeric number, HANumber* sender);
void on_light2_slider(HANumeric number, HANumber* sender);

// --- Timers externos (definidos em main.cpp ou comm_serial.cpp) ---
extern unsigned long loopDelay_mqtt;
extern unsigned long loopDelay_send_mqtt;

// --- Configuração do dispositivo HA ---
extern String manufacturer;
extern String model;


// --- Estados de rede do ESP32 (NÃO vêm do STM32) ---
extern bool bt_connected;
extern bool wifi_connected;
extern bool ha_connected;
extern bool ha_enabled;

// --- Configurações de conexão HA ---
extern String ha_ip;
extern String ha_user;
extern String ha_pwd;
extern String ha_device_name;

#endif