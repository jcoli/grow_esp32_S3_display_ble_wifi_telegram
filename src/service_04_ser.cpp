/**
Version: 0a
Tecnocoli - 08/2024
jcoli - Jeferson Coli - jcoli@tecnocoli.com.br    
STM32F103C8 - Grow Sensors
**/

#include "service_04_ser.h"

void on_service_04_ser(String line_in){
 
    split_msg_5(line_in);
    // int e = toHexc(retMsg5[2]);
    int i = (retMsg5[2]).toInt();
    // Serial.print("Serv 4: ");
    // Serial.print(line_in);
    // Serial.print(" -- ");
    // Serial.println(i);
    

    switch (i) {
        case 0x00:
            // Serial.println("on/off 0x04 0x00 Fan Desum");
            com_ser04_0x00(retMsg5[3]);
            break;
        case 0x01:
            // Serial.println("on/off 0x04 0x01 Fan1 Insu");
            com_ser04_0x01(retMsg5[3]);
            break;       
        case 0x02:
            // Serial.println("on/off 0x04 0x02 Fan2 Insu");
            com_ser04_0x02(retMsg5[3]);
            break;
        case 0x03:
            // Serial.println("on/off 0x04 0x02 Fan2 Insu");
            com_ser04_0x03(retMsg5[3]);
            break;
        case 0x04:
            // Serial.println("on/off 0x04 0x02 Fan2 Insu");
            com_ser04_0x04(retMsg5[3]);
            break;
        case 0x05:
            // Serial.println("on/off 0x04 0x02 Fan2 Insu");
            com_ser04_0x05(retMsg5[3]);
            break;
        case 0x06:
            // Serial.println("on/off 0x04 0x06 Lights");
            com_ser04_0x06(retMsg5[3]);
            break;
        case 0x07:
            // Serial.println("on/off 0x04 0x06 Lights");
            com_ser04_0x07(retMsg5[3]);
            break;
        case 0x08:
            // Serial.println("on/off 0x04 0x06 Lights");
            com_ser04_0x08(retMsg5[3]);
            break;
        case 0x09:
            // Serial.println("on/off 0x04 0x06 Lights");
            com_ser04_0x09(retMsg5[3]);
            break;
        case 0x0A:
            Serial.println("Realy 2 on/off");
            com_ser04_0x0A(retMsg5[3]);
            break;    
        case 0x0B:
            // Serial.println("on/off 0x04 0x0B Bomba Rega");
            com_ser04_0x0B(retMsg5[3]);
            break;                        
        case 0x0C:
            // Serial.println("on/off 0x04 0x0B Um");
            com_ser04_0x0C(retMsg5[3]);
            break;                        
        case 0x0D:
            // Serial.println("on/off 0x04 0x0D");
            com_ser04_0x0D(retMsg5[3]);
            break;
        case 0x0E:
            // Serial.println("on/off 0x04 0x0E");
            com_ser04_0x0E(retMsg5[3]);
       
         
     }
    mqtt_update();
    
    
}

void com_ser04_0x00(String command){
    fan1_inf_on = bool(command  == "1");
    Serial.print("fan 01 svc4: ");
    Serial.print(command);
    Serial.print(" -- ");
    Serial.println(fan1_inf_on);
}

void com_ser04_0x01(String command){
    fan2_inf_on = bool(command  == "1");
}

void com_ser04_0x02(String command){
    fan3_inf_on = bool(command  == "1");
}

void com_ser04_0x03(String command){
    light1_on = bool(command  == "1");
}

void com_ser04_0x04(String command){
    pump_dehum_on = bool(command  == "1"); 
}

void com_ser04_0x05(String command){
    pump_hum_on = bool(command  == "1"); 
}

void com_ser04_0x06(String command){
    pump1_irr_on = bool(command == "1"); 
}

void com_ser04_0x07(String command){
    hum_1_on = bool(command == "1");
}

void com_ser04_0x08(String command){
    dehum_1_on = bool(command == "1");
}
 
void com_ser04_0x09(String command){
    // Serial.print("on_service_04_ser: ");
    // Serial.println(bool(command == "1"));
    relay_1_on =bool(command == "1");
}

void com_ser04_0x0A(String command){
    relay_2_on = bool(command == "1");
    Serial.print("RElay 2 0x0A");
    
}


void com_ser04_0x0B(String command){
    relay_3_on = bool(command == "1");
}


void com_ser04_0x0C(String command){
    relay_4_on = bool(command == "1");
}

void com_ser04_0x0D(String command){
    relay_5_on = bool(command == "1");
}

void com_ser04_0x0E(String command){
    relay_6_on = bool(command == "1");
} 





