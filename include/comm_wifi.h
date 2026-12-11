/**
Version: 0a
Tecnocoli - 04/2024
jcoli - Jeferson Coli - jcoli@teccnocoli.com.br
espwroom32 - Grown
**/

// comm_wifi.h
#ifndef COMM_WIFI_H
#define COMM_WIFI_H

#include <Arduino.h>
#include <WiFi.h>
#include <WiFiUdp.h>
#include <NTPClient.h>
#include <time.h>        // ← necessário para strftime
#include "comm_serial.h"
#include "defines.h"
#include "mqtt_control.h"
#include "display.h"
#include "ui/ui.h"
#include "ui/vars.h"
#include "ui/screens.h"
#include "comm_telegram.h"

#define WIFI_SSID "Area51"
#define WIFI_PASS "shady6565"
#define NTP_SERVER "pool.ntp.org"
#define GMT_OFFSET_SEC (-3 * 3600)  // UTC-3

extern bool wifi_enabled;
// extern bool wifi_alive;
extern bool wifi_connected;

extern String dateTimeActual;
extern unsigned long epoch;
 
extern String Ssid[2][10];
extern String ssid_name;
extern String ssid_pwd;
extern String ha_ip;
extern String ha_user;
extern String ha_pwd;


static WiFiUDP ntpUDP;
static NTPClient timeClient(ntpUDP, NTP_SERVER, GMT_OFFSET_SEC);
static unsigned long lastNtpSync = 0;
// const unsigned long NTP_SYNC_INTERVAL = 60000; // 30 min
static bool wifiInitialized = false;
static bool tzConfigured = false; 



void initWiFi(); 
void handleWiFiLoop();
void sendTimeToSTM32();
String buildDateTimeMessage();
void sendWiFiStatus(bool connected); 
String getFormattedDateTime();

#endif