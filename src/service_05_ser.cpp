/**
Version: 0a
Tecnocoli - 08/2024
jcoli - Jeferson Coli - jcoli@tecnocoli.com.br    
STM32F103C8 - Grow Sensors
**/

#include "service_05_ser.h"




void on_service_05_ser(String line_in){
    // Serial.println("on service 5");

    split_msg_5(line_in);
    
    int i = retMsg5[2].toInt(); 
    switch (i) {
        case 0x00:
            // Serial.println("pwm 0x05 0x00 Fan 1 Desum");
            com_ser05_0x00(retMsg5[3].toInt());
            break;
        case 0x01:
            // Serial.println("on/off 0x04 0x01 Fan2 Insu");
            com_ser05_0x01(retMsg5[3].toInt());
            break;       
         case 0x02:
            // Serial.println("on/off 0x04 0x01 Fan1 Insu");
            com_ser05_0x02(retMsg5[3].toInt());
            break;           
        case 0x03:
            // Serial.println("on/off 0x04 0x06 Lights");
            com_ser05_0x03(retMsg5[3].toInt());
            break;
    }
    
    mqtt_update();
}

void com_ser05_0x00(int com_pwm){
    fan1_inf_pwm = com_pwm;
}

void com_ser05_0x01(int com_pwm){
    
    fan2_inf_pwm = com_pwm;  
    // Serial.println("++++++++++++++++++++++++++++++++++");
    // Serial.println("++++++++++++++++++++++++++++++++++");
    // Serial.println("on_service_05_ser 0x00");
    // Serial.println(retMsg5[3]);
    // Serial.println(retMsg5[3].toInt());
    // Serial.println(com_pwm);
    // Serial.println(fan2_inf_pwm);
    // Serial.println("++++++++++++++++++++++++++++++++++");
    // Serial.println("++++++++++++++++++++++++++++++++++");  
}
 
void com_ser05_0x02(int com_pwm){
    fan3_inf_pwm = com_pwm;    
}

void com_ser05_0x03(int com_pwm){
    light_pwm = com_pwm;
}

