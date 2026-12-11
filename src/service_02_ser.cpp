/**
Version: 0a
Tecnocoli - 08/2024
jcoli - Jeferson Coli - jcoli@tecnocoli.com.br    
STM32F103C8 - Grow Sensors
**/

#include "service_02_ser.h"






void on_service_02_ser(String line_in){
    split_msg_5(line_in);
    // int i = toHexc(retMsg5[2]);
    int i = (retMsg5[2]).toInt();
    // Serial.print("on_service_02_ser: ");
    // Serial.println(line_in);
    // Serial.println(i);
    switch (i) {
        case 0x00:
            temp_int = retMsg5[3].toFloat();
            break;
        case 0x01:
            temp_ext = retMsg5[3].toFloat();
            break;    
        case 0x02:
            hum_int = retMsg5[3].toFloat();
            break;
        case 0x03:
            hum_ext = retMsg5[3].toFloat();
            break;    
        case 0x04:
            co2_int = retMsg5[3].toFloat();
            break;    
        case 0x05:
            co2_ext = retMsg5[3].toFloat();
            break;    
        case 0x06:
            vpd_int = retMsg5[3].toFloat();
            break;    
        case 0x07:
            light_1_int = retMsg5[3].toFloat();
            break;    
        case 0x08:
            soil_1_hum = retMsg5[3].toFloat();
            break;    
        case 0x09:
            soil_2_hum = retMsg5[3].toFloat();
            break; 
    }           
}