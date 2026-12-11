#ifndef EEZ_LVGL_UI_VARS_H
#define EEZ_LVGL_UI_VARS_H

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

// enum declarations

// Flow global variables

enum FlowGlobalVariables {
    FLOW_GLOBAL_VARIABLE_NONE
};

// Native global variables

extern const char *get_var_temp_int();
extern void set_var_temp_int(const char *value);
extern const char *get_var_temp_ext();
extern void set_var_temp_ext(const char *value);
extern const char *get_var_hum_int();
extern void set_var_hum_int(const char *value);
extern const char *get_var_hum_ext();
extern void set_var_hum_ext(const char *value);
extern const char *get_var_time();
extern void set_var_time(const char *value);
extern const char *get_var_date();
extern void set_var_date(const char *value);
extern const char *get_var_vpd();
extern void set_var_vpd(const char *value);
extern bool get_var_level_irrig_l();
extern void set_var_level_irrig_l(bool value);
extern bool get_var_level_irrig_ll();
extern void set_var_level_irrig_ll(bool value);
extern bool get_var_level_hum_l();
extern void set_var_level_hum_l(bool value);
extern int32_t get_var_water_alert();
extern void set_var_water_alert(int32_t value);
extern int32_t get_var_screen_index();
extern void set_var_screen_index(int32_t value);
extern bool get_var_wifi_connected();
extern void set_var_wifi_connected(bool value);
extern bool get_var_bt_connected();
extern void set_var_bt_connected(bool value);
extern bool get_var_ha_connected();
extern void set_var_ha_connected(bool value);
extern bool get_var_fan1_inf_on();
extern void set_var_fan1_inf_on(bool value);
extern bool get_var_fan2_inf_on();
extern void set_var_fan2_inf_on(bool value);
extern bool get_var_fan3_inf_on();
extern void set_var_fan3_inf_on(bool value);
extern const char *get_var_fan1_pwm_str();
extern void set_var_fan1_pwm_str(const char *value);
extern const char *get_var_fan2_pwm_str();
extern void set_var_fan2_pwm_str(const char *value);
extern const char *get_var_fan3_pwm_str();
extern void set_var_fan3_pwm_str(const char *value);
extern bool get_var_light1_on();
extern void set_var_light1_on(bool value);
extern const char *get_var_light_pwm_str();
extern void set_var_light_pwm_str(const char *value);
extern bool get_var_relay_1_on();
extern void set_var_relay_1_on(bool value);
extern bool get_var_relay_2_on();
extern void set_var_relay_2_on(bool value);
extern bool get_var_relay_3_on();
extern void set_var_relay_3_on(bool value);
extern bool get_var_relay_4_on();
extern void set_var_relay_4_on(bool value);
extern const char *get_var_light_on_time_str();
extern void set_var_light_on_time_str(const char *value);
extern const char *get_var_light_off_time_str();
extern void set_var_light_off_time_str(const char *value);
extern const char *get_var_irr_1_time_str();
extern void set_var_irr_1_time_str(const char *value);
extern const char *get_var_irr_2_time_str();
extern void set_var_irr_2_time_str(const char *value);
extern const char *get_var_fan_pwm_light_str();
extern void set_var_fan_pwm_light_str(const char *value);
extern const char *get_var_fan_pwm_dark_str();
extern void set_var_fan_pwm_dark_str(const char *value);

#ifdef __cplusplus
}
#endif

#endif /*EEZ_LVGL_UI_VARS_H*/