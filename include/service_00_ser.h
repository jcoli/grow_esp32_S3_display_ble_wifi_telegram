/**
Version: 0a
Tecnocoli - 08/2024
jcoli - Jeferson Coli - jcoli@tecnocoli.com.br    
STM32F103C8 - Grow Sensors
**/
#include <Arduino.h>

#ifndef __SERVICE_00_SER_H__
#define __SERVICE_00_SER_H__

#include <Arduino.h>
#include "tools.h" 

void on_service_00_ser(String line_in);

void com_ser00_0x00(String command);
void com_ser00_0x01(String command); 
void com_ser00_0x02(String command);
void com_ser00_0x03(String command);
void com_ser00_0x04(String command);
void com_ser00_0x05(String command);
void com_ser00_0x06(String command);
void com_ser00_0x07(String command);
void com_ser00_0x08(String command);
void com_ser00_0x09(String command);
void com_ser00_0x0A(String command);
void com_ser00_0x0B(String command);
void com_ser00_0x0C(String command);
void com_ser00_0x0D(String command);
void com_ser00_0x0E(String command);
void com_ser00_0x0F(String command);
void com_ser00_0x10(String command);
void com_ser00_0x11(String command);
void com_ser00_0x12(String command);
void com_ser00_0x13(String command);
void com_ser00_0x14(String command);
void com_ser00_0x15(String command);
void com_ser00_0x16(String command);
void com_ser00_0x17(String command);
void com_ser00_0x18(String command);
void com_ser00_0x19(String command);
void com_ser00_0x1A(String command);
void com_ser00_0x1B(String command);
void com_ser00_0x1C(String command);
void com_ser00_0x1D(String command);
void com_ser00_0x1E(String command);
void com_ser00_0x1F(String command);
void com_ser00_0x20(String command);
void com_ser00_0x21(String command);
void com_ser00_0x22(String command);
void com_ser00_0x23(String command);
void com_ser00_0x24(String command);

extern bool first_run;

extern int language;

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


#endif