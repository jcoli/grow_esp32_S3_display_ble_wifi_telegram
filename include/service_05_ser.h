/**
Version: 0a
Tecnocoli - 08/2024
jcoli - Jeferson Coli - jcoli@tecnocoli.com.br    
STM32F103C8 - Grow Sensors
**/
#include <Arduino.h>

#ifndef __SERVICE_05_SER_H__
#define __SERVICE_05_SER_H__

#include <Arduino.h>
#include "tools.h" 
#include "mqtt_control.h"

void on_service_05_ser(String line_in);
void com_ser05_0x00(int com_pwm);
void com_ser05_0x01(int com_pwm);
void com_ser05_0x02(int com_pwm);
void com_ser05_0x03(int com_pwm);

extern byte minutes; 
extern byte hours; 
extern byte weekDay;
extern byte day;
extern byte month;
extern byte year;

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
// extern int fan3_inf_pwm_stp;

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

extern bool fan_hum_on;
extern bool light_on;
extern bool pump_irr_on;
extern bool hum_on;

extern bool relay_1_on;
extern bool relay_2_on;

extern bool hum_1_on;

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


//Service 05
extern float fan_dehum_pwm;
extern float fan1_inf_pwm;
extern float fan2_inf_pwm;
extern float fan3_inf_pwm;
extern float fan_hum_pwm;
extern float fanP_dehum_pwm;
extern float fanP_hum_pwm;
extern float light_pwm;

// extern String line1;
extern String retMsg5[5];



#endif