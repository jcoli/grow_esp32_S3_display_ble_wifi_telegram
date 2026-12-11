#include <Arduino.h>
#include "ui/vars.h"
#include <cstring> // Para strlcpy

// ============================================================================
// VARIÁVEIS INTERNAS (O "Banco de Dados" da UI)
// ============================================================================

// --- STRINGS DE SENSORES ---
static char _temp_int[32] = "--.-";
static char _temp_ext[32] = "--.-";
static char _hum_int[32] = "--.-";
static char _hum_ext[32] = "--.-";
static char _time[32] = "00:00";
static char _date[32] = "00/00";
static char _vpd[32] = "0.00";

// --- STRINGS DE PWM (StatesScreen) ---
static char _fan1_pwm_str[16] = "0%";
static char _fan2_pwm_str[16] = "0%";
static char _fan3_pwm_str[16] = "0%";
static char _light_pwm_str[16] = "0%";

// --- STRINGS DE SETTINGS (SettingsScreen) ---
static char _light_on_time_str[16] = "00:00";
static char _light_off_time_str[16] = "00:00";
static char _irr_1_time_str[16] = "00:00";
static char _irr_2_time_str[16] = "00:00";

// --- STRINGS DE SETTINGS (PWMs dos Fans) ---
static char _fan_pwm_light_str[16] = "0%";
static char _fan_pwm_dark_str[16] = "0%";


// --- BOOLEANS ---
static bool _level_irrig_l = false;
static bool _level_irrig_ll = false;
static bool _level_hum_l = false;
static bool _wifi_connected = false;
static bool _bt_connected = false;
static bool _ha_connected = false;

// Atuadores
static bool _fan1_on = false;
static bool _fan2_on = false;
static bool _fan3_on = false;
static bool _light_on = false;
static bool _relay_1_on = false;
static bool _relay_2_on = false;
static bool _relay_3_on = false;
static bool _relay_4_on = false;

// --- INTEGERS ---
static int32_t _water_alert = 0;
static int32_t _screen_index = 0;


// ============================================================================
// IMPLEMENTAÇÃO DOS GETTERS E SETTERS
// ============================================================================

// --- STRINGS: SENSORES ---
void set_var_temp_int(const char *value) { if (value) strlcpy(_temp_int, value, sizeof(_temp_int)); }
const char *get_var_temp_int() { return _temp_int; }

void set_var_temp_ext(const char *value) { if (value) strlcpy(_temp_ext, value, sizeof(_temp_ext)); }
const char *get_var_temp_ext() { return _temp_ext; }

void set_var_hum_int(const char *value) { if (value) strlcpy(_hum_int, value, sizeof(_hum_int)); }
const char *get_var_hum_int() { return _hum_int; }

void set_var_hum_ext(const char *value) { if (value) strlcpy(_hum_ext, value, sizeof(_hum_ext)); }
const char *get_var_hum_ext() { return _hum_ext; }

void set_var_time(const char *value) { if (value) strlcpy(_time, value, sizeof(_time)); }
const char *get_var_time() { return _time; }

void set_var_date(const char *value) { if (value) strlcpy(_date, value, sizeof(_date)); }
const char *get_var_date() { return _date; }

void set_var_vpd(const char *value) { if (value) strlcpy(_vpd, value, sizeof(_vpd)); }
const char *get_var_vpd() { return _vpd; }

// --- STRINGS: PWMs ---
void set_var_fan1_pwm_str(const char *value) { if (value) strlcpy(_fan1_pwm_str, value, sizeof(_fan1_pwm_str)); }
const char *get_var_fan1_pwm_str() { return _fan1_pwm_str; }

void set_var_fan2_pwm_str(const char *value) { if (value) strlcpy(_fan2_pwm_str, value, sizeof(_fan2_pwm_str)); }
const char *get_var_fan2_pwm_str() { return _fan2_pwm_str; }

void set_var_fan3_pwm_str(const char *value) { if (value) strlcpy(_fan3_pwm_str, value, sizeof(_fan3_pwm_str)); }
const char *get_var_fan3_pwm_str() { return _fan3_pwm_str; }

void set_var_light_pwm_str(const char *value) { if (value) strlcpy(_light_pwm_str, value, sizeof(_light_pwm_str)); }
const char *get_var_light_pwm_str() { return _light_pwm_str; }

// --- STRINGS: SETTINGS ---
void set_var_light_on_time_str(const char *value) { if (value) strlcpy(_light_on_time_str, value, sizeof(_light_on_time_str)); }
const char *get_var_light_on_time_str() { return _light_on_time_str; }

void set_var_light_off_time_str(const char *value) { if (value) strlcpy(_light_off_time_str, value, sizeof(_light_off_time_str)); }
const char *get_var_light_off_time_str() { return _light_off_time_str; }

void set_var_irr_1_time_str(const char *value) { if (value) strlcpy(_irr_1_time_str, value, sizeof(_irr_1_time_str)); }
const char *get_var_irr_1_time_str() { return _irr_1_time_str; }

void set_var_irr_2_time_str(const char *value) { if (value) strlcpy(_irr_2_time_str, value, sizeof(_irr_2_time_str)); }
const char *get_var_irr_2_time_str() { return _irr_2_time_str; }

// --- BOOLEANS: CONECTIVIDADE E ALERTAS ---
void set_var_wifi_connected(bool value) { _wifi_connected = value; }
bool get_var_wifi_connected() { return _wifi_connected; }

void set_var_bt_connected(bool value) { _bt_connected = value; }
bool get_var_bt_connected() { return _bt_connected; }

void set_var_ha_connected(bool value) { _ha_connected = value; }
bool get_var_ha_connected() { return _ha_connected; }

void set_var_level_irrig_l(bool value) { _level_irrig_l = value; }
bool get_var_level_irrig_l() { return _level_irrig_l; }

void set_var_level_irrig_ll(bool value) { _level_irrig_ll = value; }
bool get_var_level_irrig_ll() { return _level_irrig_ll; }

void set_var_level_hum_l(bool value) { _level_hum_l = value; }
bool get_var_level_hum_l() { return _level_hum_l; }

// --- BOOLEANS: ATUADORES ---
void set_var_fan1_inf_on(bool value) { _fan1_on = value; }
bool get_var_fan1_inf_on() { return _fan1_on; }

void set_var_fan2_inf_on(bool value) { _fan2_on = value; }
bool get_var_fan2_inf_on() { return _fan2_on; }

void set_var_fan3_inf_on(bool value) { _fan3_on = value; }
bool get_var_fan3_inf_on() { return _fan3_on; }

void set_var_light1_on(bool value) { _light_on = value; }
bool get_var_light1_on() { return _light_on; }

void set_var_relay_1_on(bool value) { _relay_1_on = value; }
bool get_var_relay_1_on() { return _relay_1_on; }

void set_var_relay_2_on(bool value) { _relay_2_on = value; }
bool get_var_relay_2_on() { return _relay_2_on; }

void set_var_relay_3_on(bool value) { _relay_3_on = value; }
bool get_var_relay_3_on() { return _relay_3_on; }

void set_var_relay_4_on(bool value) { _relay_4_on = value; }
bool get_var_relay_4_on() { return _relay_4_on; }

// --- INTEGERS ---
void set_var_water_alert(int32_t value) { _water_alert = value; }
int32_t get_var_water_alert() { return _water_alert; }

void set_var_screen_index(int32_t value) { _screen_index = value; }
int32_t get_var_screen_index() { return _screen_index; }

// --- STRINGS: PWMs dos Fans (Settings) ---
void set_var_fan_pwm_light_str(const char *value) { if (value) strlcpy(_fan_pwm_light_str, value, sizeof(_fan_pwm_light_str)); }
const char *get_var_fan_pwm_light_str() { return _fan_pwm_light_str; }

void set_var_fan_pwm_dark_str(const char *value) { if (value) strlcpy(_fan_pwm_dark_str, value, sizeof(_fan_pwm_dark_str)); }
const char *get_var_fan_pwm_dark_str() { return _fan_pwm_dark_str; }