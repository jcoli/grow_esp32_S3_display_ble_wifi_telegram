#ifndef __COMM_TELEGRAM_H__
#define __COMM_TELEGRAM_H__

#include <Arduino.h>
#include <WiFiClientSecure.h>
#include <UniversalTelegramBot.h>
#include <time.h>
#include "comm_wifi.h"
#include <HTTPClient.h>
#include <ArduinoJson.h>

#define BOT_TOKEN "9021216833:AAFwMZ0dnOHLuJ03zjiT5198SK2xlS2U_AQ"
const String CHAT_ID = "366444052"; // <-- Agora é const String, sem #define

#define BOT_POLLING_INTERVAL 3000
#define ALERT_COOLDOWN 60000

void initTelegramBot();
void loopTelegram();
void handleTelegramCommands(int numMessages);
void handleCommandStart(const String& chat_id);
void handleCommandStatus(const String& chat_id);
void handleCommandLigarIrrigacao(const String& chat_id);
void handleCommandDesligarIrrigacao(const String& chat_id);
void handleCommandAjuda(const String& chat_id);
void checkAndSendAlerts();
void sendImmediateAlert(String message);

// ============================================================
// VARIÁVEIS GLOBAIS DO SISTEMA (declaradas em main.cpp)
// ============================================================
extern bool wifi_enabled;
// extern bool wifi_alive;
extern bool wifi_connected;

extern char responseBuffer[512];

extern String dateTimeActual;
extern unsigned long epoch;
extern time_t now;

// Service 01 - Setpoints
extern int temp_int_stp;
extern int hum_int_stp;
extern int soil_hum_stp;
extern int ph_irrig_stp;
extern int ph_hum_stp;
extern int light_hr_on_stp;
extern int light_min_on_stp;
extern int light_hr_off_stp;
extern int light_min_off_stp;
extern int pump_hr_irr_on_stp;
extern int pump_min_irr_on_stp;
extern int pump_hr_irr_off_stp;
extern int pump_min_irr_off_stp;
extern int irr_interval_stp;
extern int irr_1_hr_stp;
extern int irr_1_min_stp;
extern int irr_2_hr_stp;
extern int irr_2_min_stp;
extern int irr_3_hr_stp;
extern int irr_3_min_stp;
extern int irr_4_hr_stp;
extern int irr_4_min_stp;
extern int irr_5_hr_stp;
extern int irr_5_min_stp;
extern int irr_6_hr_stp;
extern int irr_6_min_stp;
extern int light_pwm_stp;
extern int fan1_inf_pwm_stp;
extern int fan2_inf_pwm_stp;

// Service 02 - Sensores
extern float eco2_ext;
extern float eco2_int;
extern float temp_ext;
extern float hum_ext;
extern float temp_int;
extern float hum_int;
extern float soil_1_hum;
extern float soil_2_hum;
extern float soil_3_hum;
extern float soil_4_hum;
extern float light_1_int;
extern float vpd_int;

// Service 03 - Status
extern bool level_irrig_l;
extern bool level_hum_l;
extern bool door;
extern bool ha_connected;
extern bool bt_connected;

// Service 04 - Atuadores
extern bool fan_dehum_on;
extern bool fan1_inf_on;
extern bool fan2_inf_on;
extern bool fan3_inf_on;
extern bool fan_hum_on;
extern bool light_on;
extern bool pump_irr_on;
extern bool hum_on;
extern bool relay_1_on;
extern bool relay_2_on;
extern bool hum_1_on;


// Service 05 - PWM e mensagens
extern float fan1_inf_pwm;
extern float fan2_inf_pwm;
extern float light_pwm;
extern int hum_1_pwm;

//extern String line1;
extern String retMsg5[5];


// Ponteiros globais (não alocam memória na inicialização)
extern WiFiClientSecure* secured_client;
extern UniversalTelegramBot* bot;

extern bool wifi_connected;
extern bool bot_initialized;

void initTelegramBot();
void loopTelegram();

#endif