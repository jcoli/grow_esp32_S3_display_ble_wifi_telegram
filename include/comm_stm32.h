/**
Version: 0c
Tecnocoli - 02/2026
jcoli - Jeferson Coli - jcoli@tecnocoli.com.br
ESP32 - Grown
**/

#ifndef __COMM_STM32_H__
#define __COMM_STM32_H__
#include <Arduino.h>

#include <Arduino.h>

#include "comm_serial.h"
#include "comm_bt.h"
#include "comm_wifi.h"
#include "tools.h"
#include "mqtt_control.h"

#include "service_00_ser.h"
#include "service_01_ser.h"
#include "service_02_ser.h"
#include "service_03_ser.h"
#include "service_04_ser.h"
#include "service_05_ser.h"
#include "service_06_ser.h"
#include "service_07_ser.h"
#include "service_09_ser.h"

void on_ser_comm(String line_in); 
void on_service_comm(String line_in);


// extern String retMsg2[2];
// extern String retMsg3[3];
// extern String retMsg4[4];
extern String retMsg5[5];
// extern String retMsg6[6];
// extern String retMsg7[7];
// extern String retMsg8[8];
// extern String retMsg9[9];
extern String retMsg10[10];

extern String Ssid[2][10];
extern String ssid_name;
extern String ssid_pwd;
extern String ha_ip;
extern String ha_user;
extern String ha_pwd;

 extern String line2; 

#endif