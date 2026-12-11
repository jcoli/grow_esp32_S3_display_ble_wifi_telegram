/**
Version: 0a
Tecnocoli - 08/2024
jcoli - Jeferson Coli - jcoli@tecnocoli.com.br    
STM32F103C8 - Grow Sensors
**/

#include "service_00_ser.h"


void on_service_00_ser(String line_in){
    split_msg_5(line_in);
    // int i = toHexc(retMsg5[2]);
    int i = (retMsg5[2]).toInt();
     switch (i) {
        case 0x00:
            // Serial.println("Status Temp Ext 0x03 0x00");
            com_ser00_0x00(retMsg5[3]); 
            break;
        case 0x01:
            // Serial.println("Status Temp Int 0x03 0x01");
            com_ser00_0x01(retMsg5[3]);
            break;    
        case 0x02:
            // Serial.println("Status Hum Ext 0x03 0x02");
            com_ser00_0x02(retMsg5[3]);
            break;
        case 0x03:
            // Serial.println("Status Hum Ext 0x03 0x03");
            com_ser00_0x03(retMsg5[3]);
            break;    
        case 0x04:
            // Serial.println("Status C02 Ext 0x03 0x04");
            com_ser00_0x04(retMsg5[3]);
            break;    
        case 0x05:
            // Serial.println("Status C02 Int 0x03 0x05");
            com_ser00_0x05(retMsg5[3]);
            break;    
        case 0x06:
            // Serial.println("Status Fan desum 0x03 0x06");
            com_ser00_0x06(retMsg5[3]);
            break;    
        case 0x07:
            // Serial.println("Status Fan1 0x03 0x07");
            com_ser00_0x07(retMsg5[3]);
            break;    
        case 0x08:
            // Serial.println("Status Fan2 0x03 0x08");
            com_ser00_0x08(retMsg5[3]);
            break;    
        case 0x09:
            // Serial.println("Status Light 0x03 0x09");
            com_ser00_0x09(retMsg5[3]);
            break;    
        case 0x0A:
            // Serial.println("Status Fan Peltier Insu 0x03 0x0A");
            com_ser00_0x0A(retMsg5[3]);
            break;    
        case 0x0B:
            // Serial.println("Status Fan Peltier Desum 0x03 0x0B");
            com_ser00_0x0B(retMsg5[3]);
            break;    
        case 0x0C:
            // Serial.println("Status Light 0x03 0x0C");
            com_ser00_0x0C(retMsg5[3]);
            break;
        case 0x0D:
            // Serial.println("Status Door 0x03 0x0D");
            com_ser00_0x0D(retMsg5[3]);
            break;       
        case 0x0E:
            // Serial.println("Status Water Level irrigation 0x03 0x0E");
            com_ser00_0x0E(retMsg5[3]);
            break;
        case 0x0F:
            // Serial.println("Status Water Level Hum 0x03 0x0F");
            com_ser00_0x0F(retMsg5[3]);
            break;         
        case 0x10:
            // Serial.println("Status Fan Petier 0x03 0x10");
            com_ser00_0x10(retMsg5[3]);
            break;
        case 0x11:
            // Serial.println("Status Fan Petier 0x03 0x11");
            com_ser00_0x11(retMsg5[3]);
            break;
        case 0x12:
            // Serial.println("Status Pump Desum 0x03 0x12");
            com_ser00_0x12(retMsg5[3]);
            break;
        case 0x13:
            // Serial.println("Status Pump Insu 0x03 0x13");
            com_ser00_0x13(retMsg5[3]);
            break;
        case 0x14:
            // Serial.println("Status Pump Insu 0x03 0x13");
            com_ser00_0x14(retMsg5[3]);
            break;    
        case 0x15:
            // Serial.println("Status Pump Insu 0x03 0x13");
            com_ser00_0x15(retMsg5[3]);
            break;    
        case 0x16:
            // Serial.println("Status Pump Insu 0x03 0x13");
            com_ser00_0x16(retMsg5[3]);
            break;    
        case 0x17:
            // Serial.println("Status Pump Insu 0x03 0x13");
            com_ser00_0x17(retMsg5[3]);
            break;    
        case 0x18:
            // Serial.println("Status Pump Insu 0x03 0x13");
            com_ser00_0x18(retMsg5[3]);
            break;    
        case 0x19:
            // Serial.println("Status Pump Insu 0x03 0x13");
            com_ser00_0x19(retMsg5[3]);
            break;    
        case 0x1A:
            // Serial.println("Status Pump Insu 0x03 0x13");
            com_ser00_0x1A(retMsg5[3]);
            break;    
        case 0x1B:
            // Serial.println("Status Pump Insu 0x03 0x13");
            com_ser00_0x1B(retMsg5[3]);
            break;    
        case 0x1C:
            // Serial.println("Status Pump Insu 0x03 0x13");
            com_ser00_0x1C(retMsg5[3]);
            break;    
        case 0x1D:
            // Serial.println("Status Pump Insu 0x03 0x13");
            com_ser00_0x1D(retMsg5[3]);
            break;    
        case 0x1E:
            // Serial.println("Status Pump Insu 0x03 0x13");
            com_ser00_0x1E(retMsg5[3]);
            break;    
        case 0x1F:
            // Serial.println("Status Pump Insu 0x03 0x13");
            com_ser00_0x1F(retMsg5[3]);
            break;    
        case 0x20:
            // Serial.println("Status Pump Insu 0x03 0x13");
            com_ser00_0x20(retMsg5[3]);
            break;    
        case 0x21:
            // Serial.println("Status Pump Insu 0x03 0x13");
            com_ser00_0x21(retMsg5[3]);
            break;    
        case 0x22:
            // Serial.println("Status Pump Insu 0x03 0x13");
            com_ser00_0x22(retMsg5[3]);
            break;        
        case 0x23:
            // Serial.println("Status Pump Insu 0x03 0x13");
            com_ser00_0x23(retMsg5[3]);
            break;        
        case 0x24:
            // Serial.println("Status Pump Insu 0x03 0x13");
            com_ser00_0x24(retMsg5[3]);
            break;        
     }
}

void com_ser00_0x00(String command){
    
}

void com_ser00_0x01(String command){
    
}

void com_ser00_0x02(String command){
    
}

void com_ser00_0x03(String command){
    
}

void com_ser00_0x04(String command){
    
}

void com_ser00_0x05(String command){
    
}

void com_ser00_0x06(String command){
    
}

void com_ser00_0x07(String command){
    
}

void com_ser00_0x08(String command){
    
}

void com_ser00_0x09(String command){
    
}

void com_ser00_0x0A(String command){
    
}

void com_ser00_0x0B(String command){
    
}

void com_ser00_0x0C(String command){
    
}

void com_ser00_0x0D(String command){
    
}

void com_ser00_0x0E(String command){
    
}

void com_ser00_0x0F(String command){
    
}

void com_ser00_0x10(String command){
    
}

void com_ser00_0x11(String command){
    
}

void com_ser00_0x12(String command){
    
}

void com_ser00_0x13(String command){
    
}

void com_ser00_0x14(String command){
    
}

void com_ser00_0x15(String command){
    
}

void com_ser00_0x16(String command){
    
}

void com_ser00_0x17(String command){
    
}

void com_ser00_0x18(String command){
    
}

void com_ser00_0x19(String command){
    
}

void com_ser00_0x1A(String command){
    
}

void com_ser00_0x1B(String command){
    
}

void com_ser00_0x1C(String command){
    
}

void com_ser00_0x1D(String command){
    
}

void com_ser00_0x1E(String command){
    
}

void com_ser00_0x1F(String command){
    
}

void com_ser00_0x20(String command){
    
}

void com_ser00_0x21(String command){
    
}

void com_ser00_0x22(String command){
    
}

void com_ser00_0x23(String command){
    
}

void com_ser00_0x24(String command){
    
}