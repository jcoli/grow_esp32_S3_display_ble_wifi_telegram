/**
Version: 0a
Tecnocoli - 08/2024
jcoli - Jeferson Coli - jcoli@tecnocoli.com.br    
STM32F103C8 - Grow Sensors
**/
#include <Arduino.h>

#ifndef __SERVICE_01_SER_H__
#define __SERVICE_01_SER_H__

#include <Arduino.h>

#include "defines.h"
#include "io_defines.h"
#include "tools.h"  


void on_service_01_ser(String line_in);
void com_ser01_0x00(int command);
void com_ser01_0x01(int command);
void com_ser01_0x02(int command);
void com_ser01_0x03(int command);
void com_ser01_0x04(int command);
void com_ser01_0x05(int command);
void com_ser01_0x06(int command);
void com_ser01_0x07(int command);
void com_ser01_0x08(int command);
void com_ser01_0x09(int command);
void com_ser01_0x0A(int command);
void com_ser01_0x0B(int command);
void com_ser01_0x0C(int command);
void com_ser01_0x0D(int command);
void com_ser01_0x0E(int command);
void com_ser01_0x0F(int command);
void com_ser01_0x10(int command);
void com_ser01_0x11(int command);
void com_ser01_0x12(int command);
void com_ser01_0x13(int command);
void com_ser01_0x14(int command);
void com_ser01_0x15(int command);
void com_ser01_0x16(int command);
void com_ser01_0x17(int command);
void com_ser01_0x18(int command);
void com_ser01_0x19(int command);
void com_ser01_0x1A(int command);
void com_ser01_0x1B(int command);
void com_ser01_0x1C(int command);
void com_ser01_0x1D(int command);
void com_ser01_0x1E(int command);
void com_ser01_0x1F(int command);
void com_ser01_0x20(int command);
void com_ser01_0x21(int command);
void com_ser01_0x22(int command);
void com_ser01_0x23(int command);
void com_ser01_0x24(int command);
void com_ser01_0x25(int command);
void com_ser01_0x26(int command);
void com_ser01_0x27(int command);
void com_ser01_0x28(int command);
void com_ser01_0x29(int command);
void com_ser01_0x2A(int command);
void com_ser01_0x2B(int command);
void com_ser01_0x2C(int command);
void com_ser01_0x2D(int command);
void com_ser01_0x2E(int command);
void com_ser01_0x2F(int command);
void com_ser01_0x30(int command);
void com_ser01_0x31(String command);
void com_ser01_0x32(String command);
void com_ser01_0x33(int command);
void com_ser01_0x34(int command);

extern byte minutes;
extern byte hours; 
extern byte weekDay;
extern byte day;
extern byte month;
extern byte year;

extern bool first_run;

extern int language;

//Service 01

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
extern int irr_on_stp; 
extern int irr_1_hr_stp ;
extern int irr_1_min_stp;
extern int irr_2_hr_stp;
extern int irr_2_min_stp;


extern int light_pwm_stp;
extern int fan1_inf_pwm_stp;
extern int fan2_inf_pwm_stp;
extern int fan3_inf_pwm_stp;

extern int fan1_inf_pwm_light_stp;
extern int fan2_inf_pwm_light_stp;
extern int fan3_inf_pwm_light_stp;

//Service 02
extern float eco2_ext;
extern float eco2_int;
extern float temp_ext;
extern float hum_ext;
extern float temp_ext;
extern float temp_int;
extern float hum_int;
extern float soil_1_hum;
extern float soil_2_hum;
extern float soil_3_hum;
extern float soil_4_hum;
extern float light_1_int;

//Service 03
extern bool level_irrig_l;
extern bool level_hum_l;
extern bool door;
extern bool wifi_connected;
//extern bool mqtt_connected;
extern bool bt_connected;

//Service 04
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

//Service 05
extern float fan1_inf_pwm;
extern float fan1_inf_pwm;
extern float light_pwm;
extern int hum_1_pwm;

// extern String line1;
extern String retMsg5[5];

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

extern int vpd_int_min_stp;
extern int vpd_int_max_stp;

#endif