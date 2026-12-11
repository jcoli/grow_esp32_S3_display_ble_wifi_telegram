/**
Version: 0a
Tecnocoli - 08/2024
jcoli - Jeferson Coli - jcoli@tecnocoli.com.br    
STM32F103C8 - Grow Sensors
**/
#include <Arduino.h>

#ifndef __SERVICE_04_ESP_H__
#define __SERVICE_04_ESP_H__

#include <Arduino.h>

#include "defines.h"
#include "io_defines.h"
#include "tools.h"  
#include "mqtt_control.h"

void on_service_04_ser(String line_in);
void com_ser04_0x00(String line_in);
void com_ser04_0x01(String line_in);
void com_ser04_0x02(String line_in); 
void com_ser04_0x03(String line_in);
void com_ser04_0x04(String line_in);
void com_ser04_0x05(String line_in);
void com_ser04_0x06(String line_in);
void com_ser04_0x07(String line_in);
void com_ser04_0x08(String line_in);
void com_ser04_0x09(String line_in);
void com_ser04_0x0A(String line_in);
void com_ser04_0x0B(String line_in);
void com_ser04_0x0C(String line_in);
void com_ser04_0x0D(String line_in);
void com_ser04_0x0E(String line_in);



extern byte minutes;
extern byte hours; 
extern byte weekDay;
extern byte day;
extern byte month;
extern byte year;

extern unsigned long loopDelay_pump;
extern unsigned long loopDelay_hum_pump;

extern bool first_run;

extern int language;

//Service 01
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


//Service 02
extern float temp_ext;
extern float hum_ext;
extern float temp_ext;
extern float temp_int;
extern float hum_int;
extern float soil_1_hum;
extern float light_1_int;

//Service 03
extern bool level_irrig_l;
extern bool level_hum_l;
extern bool bt_connected;

//Service 04
extern bool fan1_inf_on;
extern bool fan2_inf_on;
extern bool fan3_inf_on;
extern bool light1_on;
extern bool pump1_irr_on;
extern bool pump_hum_on;
extern bool pump_dehum_on;
extern bool hum_1_on;
extern bool dehum_1_on;
extern bool relay_1_on;
extern bool relay_2_on;
extern bool relay_3_on;
extern bool relay_4_on;
extern bool relay_5_on;
extern bool relay_6_on;

//Service 05
extern float fan1_inf_pwm;
extern float fan1_inf_pwm;
extern float light_pwm;
extern int hum_pwm;

extern bool light_on_set;
extern bool pump_irr_on_set;
extern bool pump_hum_on_set;
extern bool relay_1_on_set;
extern bool relay_2_on_set;
extern bool relay_3_on_set;
extern bool relay_4_on_set;
extern bool fan1_inf_on_set;
extern bool fan2_inf_on_set;
extern bool hum_1_on_set;

extern bool fan1_inf_pwm_set;
extern bool fan2_inf_pwm_set;
extern bool light_pwm_set;

// extern String line1;

extern String retMsg5[5];

#endif