// src/eez_vars.cpp
#include "eez_vars.h"
#include "ui/screens.h"
#include "ui/ui.h"
#include "ui/vars.h"
#include "greenhouse_instance.h"
#include "uart_protocol.h"
#include "display.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

extern bool wifi_connected;
extern bool bt_connected;
extern bool ha_connected;

static char buf_str[32];
static char buf_time[16];
static char buf_date[16];

// ============================================================================
// GETTERS — chamados pelo fluxo EEZ quando precisa ler o valor (fonte: gh)
// ============================================================================
const char* get_var_temp_int() { snprintf(buf_str, sizeof(buf_str), "%.1f", gh.getSensorValue(0)); return buf_str; }
const char* get_var_temp_ext() { snprintf(buf_str, sizeof(buf_str), "%.1f", gh.getSensorValue(1)); return buf_str; }
const char* get_var_hum_int()  { snprintf(buf_str, sizeof(buf_str), "%.1f", gh.getSensorValue(2)); return buf_str; }
const char* get_var_hum_ext()  { snprintf(buf_str, sizeof(buf_str), "%.1f", gh.getSensorValue(3)); return buf_str; }
const char* get_var_vpd()      { snprintf(buf_str, sizeof(buf_str), "%.2f", gh.getSensorValue(4)); return buf_str; }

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

bool    get_var_level_irrig_l()  { return gh.getStatusValue(0x00); }
bool    get_var_level_irrig_ll() { return gh.getStatusValue(0x01); }
bool    get_var_level_hum_l()    { return gh.getStatusValue(0x02); }
int32_t get_var_water_alert()    { return 0; }
int32_t get_var_screen_index()   { return (int32_t)Display::getCurrentScreen(); }
bool    get_var_wifi_connected() { return wifi_connected; }
bool    get_var_bt_connected()   { return bt_connected; }
bool    get_var_ha_connected()   { return ha_connected; }

bool get_var_fan1_inf_on()  { return gh.getActuatorValue(0x00); }
bool get_var_fan2_inf_on()  { return gh.getActuatorValue(0x01); }
bool get_var_fan3_inf_on()  { return gh.getActuatorValue(0x02); }
bool get_var_light1_on()    { return gh.getActuatorValue(0x03); }
bool get_var_relay_1_on()   { return gh.getActuatorValue(0x09); }
bool get_var_relay_2_on()   { return gh.getActuatorValue(0x0A); }
bool get_var_relay_3_on()   { return gh.getActuatorValue(0x0B); }
bool get_var_relay_4_on()   { return gh.getActuatorValue(0x0C); }

const char* get_var_fan1_pwm_str()  { snprintf(buf_str, sizeof(buf_str), "%.0f", (float)gh.getValueS5(0)); return buf_str; }
const char* get_var_fan2_pwm_str()  { snprintf(buf_str, sizeof(buf_str), "%.0f", (float)gh.getValueS5(1)); return buf_str; }
const char* get_var_fan3_pwm_str()  { snprintf(buf_str, sizeof(buf_str), "%.0f", (float)gh.getValueS5(2)); return buf_str; }
const char* get_var_light_pwm_str() { snprintf(buf_str, sizeof(buf_str), "%.0f", (float)gh.getValueS5(3)); return buf_str; }

const char* get_var_light_on_time_str() {
    snprintf(buf_str, sizeof(buf_str), "%02d:%02d", gh.getValueS1(0x06), gh.getValueS1(0x07));
    return buf_str;
}
const char* get_var_light_off_time_str() {
    snprintf(buf_str, sizeof(buf_str), "%02d:%02d", gh.getValueS1(0x08), gh.getValueS1(0x09));
    return buf_str;
}
const char* get_var_irr_1_time_str() {
    snprintf(buf_str, sizeof(buf_str), "%02d:%02d", gh.getValueS1(0x10), gh.getValueS1(0x11));
    return buf_str;
}
const char* get_var_irr_2_time_str() {
    snprintf(buf_str, sizeof(buf_str), "%02d:%02d", gh.getValueS1(0x12), gh.getValueS1(0x13));
    return buf_str;
}

const char* get_var_fan_pwm_light_str() { snprintf(buf_str, sizeof(buf_str), "%d", gh.getValueS1(0x18)); return buf_str; }
const char* get_var_fan_pwm_dark_str()  { snprintf(buf_str, sizeof(buf_str), "%d", gh.getValueS1(0x15)); return buf_str; }


// ============================================================================
// SETTERS DE ATUADORES — chamados pela UI quando usuario aciona switch
// (PID S4 canonico do STM32)
// ============================================================================
void set_var_fan1_inf_on(bool v) {
    if (gh.getActuatorValue(0x00) == v) return;
    gh.setActuatorValue(0x00, v);
    uart_send_value(GH_LOCAL_ID, 4, 0x00, v ? "1" : "0");
}
void set_var_fan2_inf_on(bool v) {
    if (gh.getActuatorValue(0x01) == v) return;
    gh.setActuatorValue(0x01, v);
    uart_send_value(GH_LOCAL_ID, 4, 0x01, v ? "1" : "0");
}
void set_var_fan3_inf_on(bool v) {
    if (gh.getActuatorValue(0x02) == v) return;
    gh.setActuatorValue(0x02, v);
    uart_send_value(GH_LOCAL_ID, 4, 0x02, v ? "1" : "0");
}
void set_var_light1_on(bool v) {
    if (gh.getActuatorValue(0x03) == v) return;
    gh.setActuatorValue(0x03, v);
    uart_send_value(GH_LOCAL_ID, 4, 0x03, v ? "1" : "0");
}
void set_var_relay_1_on(bool v) {
    if (gh.getActuatorValue(0x09) == v) return;
    gh.setActuatorValue(0x09, v);
    uart_send_value(GH_LOCAL_ID, 4, 0x09, v ? "1" : "0");
}
void set_var_relay_2_on(bool v) {
    if (gh.getActuatorValue(0x0A) == v) return;
    gh.setActuatorValue(0x0A, v);
    uart_send_value(GH_LOCAL_ID, 4, 0x0A, v ? "1" : "0");
}
void set_var_relay_3_on(bool v) {
    if (gh.getActuatorValue(0x0B) == v) return;
    gh.setActuatorValue(0x0B, v);
    uart_send_value(GH_LOCAL_ID, 4, 0x0B, v ? "1" : "0");
}
void set_var_relay_4_on(bool v) {
    if (gh.getActuatorValue(0x0C) == v) return;
    gh.setActuatorValue(0x0C, v);
    uart_send_value(GH_LOCAL_ID, 4, 0x0C, v ? "1" : "0");
}

void set_var_fan1_pwm_str(const char* s)  { int nv = atoi(s); if (gh.getValueS5(0) == nv) return; gh.setValueS5(0, nv); char b[8]; snprintf(b, sizeof(b), "%d", nv); uart_send_value(GH_LOCAL_ID, 5, 0, b); }
void set_var_fan2_pwm_str(const char* s)  { int nv = atoi(s); if (gh.getValueS5(1) == nv) return; gh.setValueS5(1, nv); char b[8]; snprintf(b, sizeof(b), "%d", nv); uart_send_value(GH_LOCAL_ID, 5, 1, b); }
void set_var_fan3_pwm_str(const char* s)  { int nv = atoi(s); if (gh.getValueS5(2) == nv) return; gh.setValueS5(2, nv); char b[8]; snprintf(b, sizeof(b), "%d", nv); uart_send_value(GH_LOCAL_ID, 5, 2, b); }
void set_var_light_pwm_str(const char* s) { int nv = atoi(s); if (gh.getValueS5(3) == nv) return; gh.setValueS5(3, nv); char b[8]; snprintf(b, sizeof(b), "%d", nv); uart_send_value(GH_LOCAL_ID, 5, 3, b); }
void set_var_fan_pwm_light_str(const char* s) { int nv = atoi(s); if (gh.getValueS1(0x18) == nv) return; gh.setValueS1(0x18, nv); char b[8]; snprintf(b, sizeof(b), "%d", nv); uart_send_value(GH_LOCAL_ID, 1, 0x18, b); }
void set_var_fan_pwm_dark_str(const char* s)  { int nv = atoi(s); if (gh.getValueS1(0x15) == nv) return; gh.setValueS1(0x15, nv); char b[8]; snprintf(b, sizeof(b), "%d", nv); uart_send_value(GH_LOCAL_ID, 1, 0x15, b); }

// ============================================================================
// SETTERS DE DISPLAY — exigidos por ui.c (native_vars[]) e chamados por
// display.cpp::updateGreenhouseData() apos formatar. No-op: get_var_* sempre
// retorna valor fresco de gh, entao nao ha cache para manter.
// ============================================================================
void set_var_temp_int(const char* v)       { (void)v; }
void set_var_temp_ext(const char* v)       { (void)v; }
void set_var_hum_int(const char* v)        { (void)v; }
void set_var_hum_ext(const char* v)        { (void)v; }
void set_var_vpd(const char* v)            { (void)v; }
void set_var_time(const char* v)           { (void)v; }
void set_var_date(const char* v)           { (void)v; }
void set_var_light_on_time_str(const char* v)  { (void)v; }
void set_var_light_off_time_str(const char* v) { (void)v; }
void set_var_irr_1_time_str(const char* v)     { (void)v; }
void set_var_irr_2_time_str(const char* v)     { (void)v; }

void set_var_level_irrig_l(bool v)   { (void)v; }
void set_var_level_irrig_ll(bool v)  { (void)v; }
void set_var_level_hum_l(bool v)     { (void)v; }
void set_var_water_alert(int32_t v)  { (void)v; }
void set_var_screen_index(int32_t v) { (void)v; }
void set_var_wifi_connected(bool v)  { (void)v; }
void set_var_bt_connected(bool v)    { (void)v; }
void set_var_ha_connected(bool v)    { (void)v; }

// ============================================================================
// UPDATE UI — chamado pelo loop do main.cpp
// Dispara a atualizacao dos widgets a partir de gh. Se o Display expoe
// updateGreenhouseData() como estatico, chamamos direto; se for instancia,
// use Display::instance().updateGreenhouseData() (ver display.h).
// ============================================================================
void update_ui_variables() {
    Display::updateGreenhouseData();
}