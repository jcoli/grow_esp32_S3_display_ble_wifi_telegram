/**
 * Version: 1.0 (Corrigido para GCC 14 e ESP32-S3)
 * Tecnocoli - 11/2026
 * jcoli - Jeferson Coli - jcoli@tecnocoli.com.br
 * 
 * ESTE ARQUIVO DEFINE AS VARIÁVEIS GLOBAIS DECLARADAS EM variables.h
 * A memória é alocada aqui, uma única vez.
 */

#include "variables.h"

// ============================================================
// DEFINIÇÕES GLOBAIS (Sem 'extern', com valores iniciais)
// ============================================================

// Buffers e Arrays 
char responseBuffer[512] = {0}; // Inicializa com zeros para segurança
String retMsg2[2];
String retMsg3[3];
String retMsg4[4];
String retMsg5[5];
String retMsg6[6];
String retMsg7[7];
String retMsg8[8];
String retMsg9[9];
String retMsg10[10];

// Wi-Fi, BT e HA
bool wifi_enabled = false;
bool wifi_connected = false;
bool bt_enabled = false; 
bool bt_connected = false;
bool ha_enabled = false;
bool ha_connected = false;

// Tempo e Data
String dateTimeActual = "";
unsigned long epoch = 0;
time_t now = 0; // Será atualizado pelo NTPClient

// Identificação
String manufacturer = "GreenTomato"; 
String model = "Master";

// Controle de Fluxo e Strings
bool startGrow = false;
String line = "";
String line2 = "";
bool stringComplete = false;
bool string1Complete = false;
bool string2Complete = false;

// Rede e Configurações
char ssid[20] = {0};
char pwd[20] = {0};
byte mac[6] = {0};

String ipaddress = "";
String gateway = "";
String subnet = "";
String ssid_name = "";
String ssid_pwd = "";
String ha_ip = "";
String ha_user = "";
String ha_pwd = "";
String ha_device_name = "";
String owner_name = "";
String user_name = "";
String user_pwd = "";
String bt_name = "";
String timeStampSchedule = "";

IPAddress broker_ip(192, 168, 60, 85);

// Timers de Loop (Iniciar com 0 é mais seguro que millis() global)
unsigned long loopDelay = 0;
unsigned long loopDelay_first = 0;
unsigned long loopDelay_update = 0;
unsigned long loopDelay_mqtt = 0;
unsigned long loopDelay_send_mqtt = 0;
unsigned long loopDelay_bt = 0;
unsigned long loopDelay_ntp = 0;
unsigned long loopDelay_test = 0;

bool first_run = true;
bool udp_setup = false;

// --- SERVICE 01: SETPOINTS ---
int temp_int_min_stp = 0;
int temp_int_max_stp = 0;
int hum_int_on_stp = 0;
int hum_int_min_stp = 0;
int hum_int_max_stp = 0;
int vpd_int_min_stp = 0;
int vpd_int_max_stp = 0;
int co2_min_stp = 0;
int co2_max_stp = 0;
int soil_hum_min_stp = 0;
int soil_hum_max_stp = 0;
int ph_irrig_stp = 0;
int ph_hum_stp = 0;

int light_hr_on_stp = 0;
int light_min_on_stp = 0;
int light_hr_off_stp = 0;
int light_min_off_stp = 0;

int pump1_irr_on_stp = 0;
int pump_hr_irr_on_stp = 0;
int pump_min_irr_on_stp = 0;
int pump_hr_irr_off_stp = 0;
int pump_min_irr_off_stp = 0;

int irr_interval_stp = 0;
int irr_time_stp = 0;
int irr_interval_on_stp = 0;

int irr_1_hr_stp = 0;
int irr_1_min_stp = 0;
int irr_2_hr_stp = 0;
int irr_2_min_stp = 0;
int irr_3_hr_stp = 0;
int irr_3_min_stp = 0;
int irr_4_hr_stp = 0;
int irr_4_min_stp = 0;
int irr_5_hr_stp = 0;
int irr_5_min_stp = 0;
int irr_6_hr_stp = 0;
int irr_6_min_stp = 0;

int relay_1_on_hr_stp = 0;
int relay_1_on_min_stp = 0;
int relay_1_off_hr_stp = 0;
int relay_1_off_min_stp = 0;
int relay_2_on_hr_stp = 0;
int relay_2_on_min_stp = 0;
int relay_2_off_hr_stp = 0;
int relay_2_off_min_stp = 0;
int relay_3_on_hr_stp = 0;
int relay_3_on_min_stp = 0;
int relay_3_off_hr_stp = 0;
int relay_3_off_min_stp = 0;
int relay_4_on_hr_stp = 0;
int relay_4_on_min_stp = 0;
int relay_4_off_hr_stp = 0;
int relay_4_off_min_stp = 0;
int relay_1_red_stp = 0;
int relay_2_red_stp = 0;
int relay_3_red_stp = 0;
int relay_4_red_stp = 0;

int light_pwm_stp = 0;
int fan1_inf_pwm_stp = 0;
int fan2_inf_pwm_stp = 0;
int fan3_inf_pwm_stp = 0;
int fan1_inf_pwm_light_stp = 0;
int fan2_inf_pwm_light_stp = 0;
int fan3_inf_pwm_light_stp = 0;

// --- SERVICE 02: SENSORES ---
float temp_int = 0.00;
float hum_int = 0.00;
float temp_ext = 0.00;
float hum_ext = 0.00;
float vpd_int = 0.00;
float soil_1_hum = 0.00;
float soil_2_hum = 0.00;
float soil_3_hum = 0.00;
float soil_4_hum = 0.00;
float light_1_int = 0.00;
float co2_int = 0.00;
float co2_ext = 0.00;

// --- SERVICE 03 & 04: STATUS E ATUADORES ---
bool water_irrig_1_level = false;
bool water_hum_1_level = false;
bool light1_on = false;
bool light2_on = false;
bool pump1_irr_on = false;
bool pump2_irr_on = false;
bool pump_hum_on = false;
bool pump_dehum_on = false;
bool relay_1_on = false;
bool relay_2_on = false;
bool relay_3_on = false;
bool relay_4_on = false;
bool relay_5_on = false;
bool relay_6_on = false;
bool fan1_inf_on = false;
bool fan2_inf_on = false; 
bool fan3_inf_on = false;
bool hum_1_on = false;
bool hum_2_on = false;
bool dehum_1_on = false;
bool dehum_2_on = false;

bool level_irrig_l = false;
bool level_irrig_ll = false;
bool level_hum_l = false;
bool level_hum_h = false;
bool doorState = false;

// --- SERVICE 05: PWM ---
float fan_dehum_pwm = 0.00;
float fan1_inf_pwm = 0.00;
float fan2_inf_pwm = 0.00;
float fan3_inf_pwm = 0.00;
float fan_hum_pwm = 0.00;
float fanP_dehum_pwm = 0.00;
float fanP_hum_pwm = 0.00;
float light_pwm = 0.00;