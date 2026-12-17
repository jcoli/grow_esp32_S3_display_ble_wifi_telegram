// src/eez_vars.cpp
#include "eez_vars.h"
#include "ui/screens.h"
#include "ui/ui.h"
#include "ui/vars.h"
#include "greenhouse_instance.h"
#include "uart_protocol.h"
#include "display.h"
#include <stdio.h>
#include <string.h>
#include <math.h>

// =========================================================================
// EXTERNOS (definidos em globals.cpp)
// =========================================================================
extern bool wifi_connected;
extern bool bt_connected;
extern bool ha_connected;

// =========================================================================
// BUFFER PARA GETTERS DE STRING
// =========================================================================
static char buf_str[32];
static char buf_time[16];
static char buf_date[16];

// =========================================================================
// GETTERS - Todos leem do gh (Single Source of Truth)
// =========================================================================
const char* get_var_temp_int() {
    snprintf(buf_str, sizeof(buf_str), "%.1f", gh.getFloat(2, 0, 0.0f));
    return buf_str;
}
const char* get_var_temp_ext() {
    snprintf(buf_str, sizeof(buf_str), "%.1f", gh.getFloat(2, 1, 0.0f));
    return buf_str;
}
const char* get_var_hum_int() {
    snprintf(buf_str, sizeof(buf_str), "%.1f", gh.getFloat(2, 2, 0.0f));
    return buf_str;
}
const char* get_var_hum_ext() {
    snprintf(buf_str, sizeof(buf_str), "%.1f", gh.getFloat(2, 3, 0.0f));
    return buf_str;
}
const char* get_var_vpd() {
    snprintf(buf_str, sizeof(buf_str), "%.2f", gh.getFloat(2, 4, 0.0f));
    return buf_str;
}
const char* get_var_time() {
    time_t now = time(nullptr);
    struct tm* t = localtime(&now);
    snprintf(buf_time, sizeof(buf_time), "%02d:%02d", t->tm_hour, t->tm_min);
    return buf_time;
}

const char* get_var_date() {
    time_t now = time(nullptr);
    struct tm* t = localtime(&now);
    snprintf(buf_date, sizeof(buf_date), "%02d/%02d", t->tm_mday, t->tm_mon + 1);
    return buf_date;
}

bool get_var_level_irrig_l()  { return gh.getBool(1, 2, false); }
bool get_var_level_irrig_ll() { return gh.getBool(1, 3, false); }
bool get_var_level_hum_l()    { return gh.getBool(1, 1, false); }
int32_t get_var_water_alert() { return gh.alarm_has_active() ? 1 : 0; }
int32_t get_var_screen_index(){ return (int32_t)Display::getCurrentScreen(); }

bool get_var_wifi_connected() { return wifi_connected; }
bool get_var_bt_connected()   { return bt_connected; }
bool get_var_ha_connected()   { return ha_connected; }

bool get_var_fan1_inf_on() { return gh.getBool(3, 0, false); }
bool get_var_fan2_inf_on() { return gh.getBool(3, 1, false); }
bool get_var_fan3_inf_on() { return gh.getBool(3, 2, false); }
bool get_var_light1_on()   { return gh.getBool(3, 3, false); }
bool get_var_relay_1_on()  { return gh.getBool(3, 11, false); }
bool get_var_relay_2_on()  { return gh.getBool(3, 12, false); }
bool get_var_relay_3_on()  { return gh.getBool(3, 13, false); }
bool get_var_relay_4_on()  { return gh.getBool(3, 14, false); }

const char* get_var_fan1_pwm_str() {
    snprintf(buf_str, sizeof(buf_str), "%.0f", gh.getFloat(5, 0, 0.0f));
    return buf_str;
}
const char* get_var_fan2_pwm_str() {
    snprintf(buf_str, sizeof(buf_str), "%.0f", gh.getFloat(5, 1, 0.0f));
    return buf_str;
}
const char* get_var_fan3_pwm_str() {
    snprintf(buf_str, sizeof(buf_str), "%.0f", gh.getFloat(5, 2, 0.0f));
    return buf_str;
}
const char* get_var_light_pwm_str() {
    snprintf(buf_str, sizeof(buf_str), "%.0f", gh.getFloat(5, 3, 0.0f));
    return buf_str;
}

const char* get_var_light_on_time_str() {
    int hr = gh.getInt(1, 0x06, 0);
    int mn = gh.getInt(1, 0x07, 0);
    snprintf(buf_str, sizeof(buf_str), "%02d:%02d", hr, mn);
    return buf_str;
}
const char* get_var_light_off_time_str() {
    int hr = gh.getInt(1, 0x08, 0);
    int mn = gh.getInt(1, 0x09, 0);
    snprintf(buf_str, sizeof(buf_str), "%02d:%02d", hr, mn);
    return buf_str;
}
const char* get_var_irr_1_time_str() {
    int hr = gh.getInt(1, 0x10, 0);
    int mn = gh.getInt(1, 0x11, 0);
    snprintf(buf_str, sizeof(buf_str), "%02d:%02d", hr, mn);
    return buf_str;
}
const char* get_var_irr_2_time_str() {
    int hr = gh.getInt(1, 0x12, 0);
    int mn = gh.getInt(1, 0x13, 0);
    snprintf(buf_str, sizeof(buf_str), "%02d:%02d", hr, mn);
    return buf_str;
}

const char* get_var_fan_pwm_light_str() {
    snprintf(buf_str, sizeof(buf_str), "%d", gh.getInt(4, 0, 0));
    return buf_str;
}
const char* get_var_fan_pwm_dark_str() {
    snprintf(buf_str, sizeof(buf_str), "%d", gh.getInt(4, 1, 0));
    return buf_str;
}

// =========================================================================
// SETTERS READ-ONLY (no-op) - UI não deve alterar isso diretamente
// =========================================================================
void set_var_temp_int(const char *v)         { (void)v; }
void set_var_temp_ext(const char *v)         { (void)v; }
void set_var_hum_int(const char *v)          { (void)v; }
void set_var_hum_ext(const char *v)          { (void)v; }
void set_var_vpd(const char *v)              { (void)v; }
void set_var_time(const char *v)             { (void)v; }
void set_var_date(const char *v)             { (void)v; }
void set_var_level_irrig_l(bool v)           { (void)v; }
void set_var_level_irrig_ll(bool v)          { (void)v; }
void set_var_level_hum_l(bool v)             { (void)v; }
void set_var_water_alert(int32_t v)          { (void)v; }
void set_var_screen_index(int32_t v)         { (void)v; }
void set_var_wifi_connected(bool v)          { (void)v; }
void set_var_bt_connected(bool v)            { (void)v; }
void set_var_ha_connected(bool v)            { (void)v; }

// =========================================================================
// SETTERS INTERATIVOS (UI -> gh -> STM32) COM DETECÇÃO DE MUDANÇA
// =========================================================================

void set_var_fan1_inf_on(bool v) {
    if (gh.getBool(3, 0, false) == v) return;
    gh.setBool(3, 0, v);
    uart_send_int(3, 0, v ? 1 : 0);
}
void set_var_fan2_inf_on(bool v) {
    if (gh.getBool(3, 1, false) == v) return;
    gh.setBool(3, 1, v);
    uart_send_int(3, 1, v ? 1 : 0);
}
void set_var_fan3_inf_on(bool v) {
    if (gh.getBool(3, 2, false) == v) return;
    gh.setBool(3, 2, v);
    uart_send_int(3, 2, v ? 1 : 0);
}
void set_var_light1_on(bool v) {
    if (gh.getBool(3, 3, false) == v) return;
    gh.setBool(3, 3, v);
    uart_send_int(3, 3, v ? 1 : 0);
}
void set_var_relay_1_on(bool v) {
    if (gh.getBool(3, 11, false) == v) return;
    gh.setBool(3, 11, v);
    uart_send_int(3, 11, v ? 1 : 0);
}
void set_var_relay_2_on(bool v) {
    if (gh.getBool(3, 12, false) == v) return;
    gh.setBool(3, 12, v);
    uart_send_int(3, 12, v ? 1 : 0);
}
void set_var_relay_3_on(bool v) {
    if (gh.getBool(3, 13, false) == v) return;
    gh.setBool(3, 13, v);
    uart_send_int(3, 13, v ? 1 : 0);
}
void set_var_relay_4_on(bool v) {
    if (gh.getBool(3, 14, false) == v) return;
    gh.setBool(3, 14, v);
    uart_send_int(3, 14, v ? 1 : 0);
}

void set_var_fan1_pwm_str(const char *v) {
    if (!v) return;
    float nv = atof(v);
    if (fabsf(nv - gh.getFloat(5, 0, 0.0f)) < 0.01f) return;
    gh.setFloat(5, 0, nv);
    uart_send_float(5, 0, nv);
}
void set_var_fan2_pwm_str(const char *v) {
    if (!v) return;
    float nv = atof(v);
    if (fabsf(nv - gh.getFloat(5, 1, 0.0f)) < 0.01f) return;
    gh.setFloat(5, 1, nv);
    uart_send_float(5, 1, nv);
}
void set_var_fan3_pwm_str(const char *v) {
    if (!v) return;
    float nv = atof(v);
    if (fabsf(nv - gh.getFloat(5, 2, 0.0f)) < 0.01f) return;
    gh.setFloat(5, 2, nv);
    uart_send_float(5, 2, nv);
}
void set_var_light_pwm_str(const char *v) {
    if (!v) return;
    float nv = atof(v);
    if (fabsf(nv - gh.getFloat(5, 3, 0.0f)) < 0.01f) return;
    gh.setFloat(5, 3, nv);
    uart_send_float(5, 3, nv);
}

static void send_hhmm_to_s1(const char* v, uint8_t pid_hr, uint8_t pid_min) {
    if (!v) return;
    int hr = 0, mn = 0;
    if (sscanf(v, "%d:%d", &hr, &mn) != 2) return;
    if (gh.getInt(1, pid_hr, 0) != hr) {
        gh.setInt(1, pid_hr, hr);
        uart_send_int(1, pid_hr, hr);
    }
    if (gh.getInt(1, pid_min, 0) != mn) {
        gh.setInt(1, pid_min, mn);
        uart_send_int(1, pid_min, mn);
    }
}

void set_var_light_on_time_str(const char *v)  { send_hhmm_to_s1(v, 0x06, 0x07); }
void set_var_light_off_time_str(const char *v) { send_hhmm_to_s1(v, 0x08, 0x09); }
void set_var_irr_1_time_str(const char *v)     { send_hhmm_to_s1(v, 0x10, 0x11); }
void set_var_irr_2_time_str(const char *v)     { send_hhmm_to_s1(v, 0x12, 0x13); }

void set_var_fan_pwm_light_str(const char *v) {
    if (!v) return;
    int32_t nv = atoi(v);
    if (gh.getInt(4, 0, 0) == nv) return;
    gh.setInt(4, 0, nv);
    uart_send_int(4, 0, nv);
}
void set_var_fan_pwm_dark_str(const char *v) {
    if (!v) return;
    int32_t nv = atoi(v);
    if (gh.getInt(4, 1, 0) == nv) return;
    gh.setInt(4, 1, nv);
    uart_send_int(4, 1, nv);
}

// =========================================================================
// ATUALIZAÇÃO DE UI (não precisa mais empurrar valores, get_var_xxx já lê gh)
// =========================================================================
void update_ui_variables() {
    // Mantido vazio: o EEZ Flow lê via get_var_xxx() durante tick.
    // Se quiser forçar algo específico, use aqui.
}