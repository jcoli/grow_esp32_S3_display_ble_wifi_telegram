/**
 * Version: 1.0 (Corrigido para GCC 14 e ESP32-S3)
 * Tecnocoli - 11/2026
 * jcoli - Jeferson Coli - jcoli@tecnocoli.com.br
 */

#ifndef __VARIABLES_H__
#define __VARIABLES_H__

#include <Arduino.h>
#include <IPAddress.h>
#include <time.h>

// ============================================================
// DECLARAÇÕES GLOBAIS (extern)
// O 'extern' diz ao compilador: "Esta variável existe, mas 
// a memória será alocada em um arquivo .cpp".
// ============================================================

// Buffers e Arrays
extern char responseBuffer[512];
extern String retMsg2[2];
extern String retMsg3[3]; 
extern String retMsg4[4];
extern String retMsg5[5];
extern String retMsg6[6];
extern String retMsg7[7];
extern String retMsg8[8];
extern String retMsg9[9];
extern String retMsg10[10];

// Wi-Fi, BT e HA
extern bool wifi_enabled;
extern bool wifi_connected;
extern bool bt_enabled; 
extern bool bt_connected;
extern bool ha_enabled;
extern bool ha_connected;

// Tempo e Data
extern String dateTimeActual;
extern unsigned long epoch;
extern time_t now;

// Identificação
extern String manufacturer; 
extern String model;

// Controle de Fluxo e Strings
extern bool startGrow;
extern String line;
extern String line2;
extern bool stringComplete;
extern bool string1Complete;
extern bool string2Complete;

// Rede e Configurações
extern char ssid[20];
extern char pwd[20];
extern byte mac[6];
extern String ipaddress;
extern String gateway;
extern String subnet;
extern String ssid_name;
extern String ssid_pwd;
extern String ha_ip;
extern String ha_user;
extern String ha_pwd;
extern String ha_device_name;
extern String owner_name;
extern String user_name;
extern String user_pwd;
extern String bt_name;
extern String timeStampSchedule;
extern IPAddress broker_ip;

// Timers de Loop (inicializados com 0 no .cpp para segurança)
extern unsigned long loopDelay;
extern unsigned long loopDelay_first;
extern unsigned long loopDelay_update;
extern unsigned long loopDelay_mqtt;
extern unsigned long loopDelay_send_mqtt;
extern unsigned long loopDelay_bt;
extern unsigned long loopDelay_ntp;
extern unsigned long loopDelay_test;

extern bool first_run;
extern bool udp_setup;

// --- SERVICE 01: SETPOINTS ---
extern int temp_int_min_stp;
extern int temp_int_max_stp;
extern int hum_int_on_stp;
extern int hum_int_min_stp;
extern int hum_int_max_stp;
extern int vpd_int_min_stp;
extern int vpd_int_max_stp;
extern int co2_min_stp;
extern int co2_max_stp;
extern int soil_hum_min_stp;
extern int soil_hum_max_stp;
extern int ph_irrig_stp;
extern int ph_hum_stp;

extern int light_hr_on_stp;
extern int light_min_on_stp;
extern int light_hr_off_stp;
extern int light_min_off_stp;

extern int pump1_irr_on_stp;
extern int pump_hr_irr_on_stp;
extern int pump_min_irr_on_stp;
extern int pump_hr_irr_off_stp;
extern int pump_min_irr_off_stp;

extern int irr_interval_stp;
extern int irr_time_stp;
extern int irr_interval_on_stp;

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

extern int relay_1_on_hr_stp;
extern int relay_1_on_min_stp;
extern int relay_1_off_hr_stp;
extern int relay_1_off_min_stp;
extern int relay_2_on_hr_stp;
extern int relay_2_on_min_stp;
extern int relay_2_off_hr_stp;
extern int relay_2_off_min_stp;
extern int relay_3_on_hr_stp;
extern int relay_3_on_min_stp;
extern int relay_3_off_hr_stp;
extern int relay_3_off_min_stp;
extern int relay_4_on_hr_stp;
extern int relay_4_on_min_stp;
extern int relay_4_off_hr_stp;
extern int relay_4_off_min_stp;
extern int relay_1_red_stp;
extern int relay_2_red_stp;
extern int relay_3_red_stp;
extern int relay_4_red_stp;

extern int light_pwm_stp;
extern int fan1_inf_pwm_stp;
extern int fan2_inf_pwm_stp;
extern int fan3_inf_pwm_stp;
extern int fan1_inf_pwm_light_stp;
extern int fan2_inf_pwm_light_stp;
extern int fan3_inf_pwm_light_stp;

// --- SERVICE 02: SENSORES ---
extern float temp_int;
extern float hum_int;
extern float temp_ext;
extern float hum_ext;
extern float vpd_int;
extern float soil_1_hum;
extern float soil_2_hum;
extern float soil_3_hum;
extern float soil_4_hum;
extern float light_1_int;
extern float co2_int;
extern float co2_ext;

// --- SERVICE 03 & 04: STATUS E ATUADORES ---
extern bool water_irrig_1_level;
extern bool water_hum_1_level;
extern bool light1_on;
extern bool light2_on;
extern bool pump1_irr_on;
extern bool pump2_irr_on;
extern bool pump_hum_on;
extern bool pump_dehum_on;
extern bool relay_1_on;
extern bool relay_2_on;
extern bool relay_3_on;
extern bool relay_4_on;
extern bool relay_5_on;
extern bool relay_6_on;
extern bool fan1_inf_on;
extern bool fan2_inf_on; 
extern bool fan3_inf_on;
extern bool hum_1_on;
extern bool hum_2_on;
extern bool dehum_1_on;
extern bool dehum_2_on;

extern bool level_irrig_l;
extern bool level_irrig_ll;
extern bool level_hum_l;
extern bool level_hum_h;
extern bool doorState;

// --- SERVICE 05: PWM ---
extern float fan_dehum_pwm;
extern float fan1_inf_pwm;
extern float fan2_inf_pwm;
extern float fan3_inf_pwm;
extern float fan_hum_pwm;
extern float fanP_dehum_pwm;
extern float fanP_hum_pwm;
extern float light_pwm;

#endif // __VARIABLES_H__