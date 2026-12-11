/**
Version: 0c
Tecnocoli - 02/2026
jcoli - Jeferson Coli - jcoli@tecnocoli.com.br
ESP32 - Grown
**/

#ifndef __MQTT_CONTROL_H__
#define __MQTT_CONTROL_H__

#include <Arduino.h>
#include <ArduinoHA.h> 
#include <WiFi.h>

#include "defines.h" 
#include "tools.h"
#include "comm_serial.h"
#include "comm_stm32.h"
#include "comm_bt.h"


void mqtt_begin();
void mqtt_loop();
void mqtt_update();
void printValues();
void on_fan1(bool state, HASwitch* sender);
void on_fan2(bool state, HASwitch* sender);
void on_fan3(bool state, HASwitch* sender);
void on_light1(bool state, HASwitch* sender);
void on_light2(bool state, HASwitch* sender);
void on_pump_irr(bool state, HASwitch* sender);
void on_hum_1(bool state, HASwitch* sender);
void on_hum_2(bool state, HASwitch* sender);
void on_relay1(bool state, HASwitch* sender);
void on_relay2(bool state, HASwitch* sender);
void on_relay3(bool state, HASwitch* sender);
void on_relay4(bool state, HASwitch* sender);
void on_relay5(bool state, HASwitch* sender);
void on_relay6(bool state, HASwitch* sender);
void on_dehum_1(bool state, HASwitch* sender);
void on_dehum_2(bool state, HASwitch* sender); 
void on_irrig_1(bool state, HASwitch* sender);
void on_irrig_2(bool state, HASwitch* sender);
void on_fan1_slider(HANumeric number, HANumber* sender);
void on_fan2_slider(HANumeric number, HANumber* sender);
void on_fan3_slider(HANumeric number, HANumber* sender);
void on_light1_slider(HANumeric number, HANumber* sender);
void on_light2_slider(HANumeric number, HANumber* sender);
void handleMQTTLoop();
bool mqttInit();
void sendHaStatus(bool connected);

extern unsigned long loopDelay_mqtt;
extern unsigned long loopDelay_send_mqtt;



extern String manufacturer;
extern String model;

extern bool bt_connected;
extern bool wifi_connected;
extern bool ha_connected;
extern bool ha_enabled;

extern String ha_ip;
extern String ha_user;
extern String ha_pwd;
extern String ha_device_name;

extern bool fan1_inf_on;
extern bool fan2_inf_on;
extern bool fan3_inf_on;
extern bool light1_on;
extern bool light2_on;


extern bool hum_1_on;
extern bool hum_2_on;
extern bool dehum_1_on;
extern bool dehum_2_on;
extern bool relay_1_on;
extern bool relay_2_on;
extern bool relay_3_on;
extern bool relay_4_on;
extern bool relay_5_on;
extern bool relay_6_on;
extern bool pump1_irr_on;
extern bool pump2_irr_on;
extern bool pump_hum_on;
extern bool pump_dehum_on;

extern bool level_irrig_l;
extern bool level_irrig_ll;
extern bool level_hum_l;
extern bool level_hum_h;


extern float fan_dehum_pwm;
extern float fan1_inf_pwm;
extern float fan2_inf_pwm;
extern float fan3_inf_pwm;
extern float fan_hum_pwm;
extern float fanP_dehum_pwm;
extern float fanP_hum_pwm;
extern float light_pwm; 

extern float co2_ext;
extern float co2_int;
extern float temp_int;
extern float hum_int;
extern float temp_ext;
extern float hum_ext;
extern float soil_1_hum;
extern float soil_2_hum;
extern float soil_3_hum;
extern float soil_4_hum;
extern float light_1_int;









#endif