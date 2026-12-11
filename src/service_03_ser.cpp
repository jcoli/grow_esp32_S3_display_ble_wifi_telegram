/**
Version: 0a
Tecnocoli - 08/2024
jcoli - Jeferson Coli - jcoli@tecnocoli.com.br    
STM32F103C8 - Grow Sensors
**/

#include "service_03_ser.h"



void on_service_03_ser(String line_in){

    split_msg_5(line_in);
    // int i = toHexc(retMsg5[2]);
    int i = (retMsg5[2]).toInt();
    // Serial.print("on_service_03_ser: ");
    // Serial.println(line_in);

    switch (i) {
        case 0x00:
            // Serial.println("Status Fan desum 0x03 0x06");
            com_ser03_0x00(retMsg5[3]);
            break;    
        case 0x01:
            // Serial.println("Status Fan1 0x03 0x07");
            com_ser03_0x01(retMsg5[3]);
            break;    
        case 0x02:
            // Serial.println("Status Door 0x03 0x0D");
            com_ser03_0x02(retMsg5[3]);
            break;       
        case 0x03:
            // Serial.println("Status WiFi 0x03 0x21");
            com_ser03_0x03(retMsg5[3]);
            break;                        
        case 0x04:
            // Serial.println("Status BlueTooth 0x03 0x22");
            com_ser03_0x04(retMsg5[3]);
            break;
        case 0x05:
            // Serial.println("Service 0x03 0x05");
            com_ser03_0x05(retMsg5[3]);
            break; 
        case 0x06:
            // Serial.println("Status MQTT 0x03 0x21");
            com_ser03_0x06(retMsg5[3]);
            break;         
     }
}


void com_ser03_0x00(String command){
    level_irrig_l = bool(command== "1");
}    
void com_ser03_0x01(String command){
    level_irrig_ll = bool(command== "1");
}    
void com_ser03_0x02(String command){
    level_hum_l = bool(command== "1");
}    
void com_ser03_0x03(String command){
    level_hum_h = bool(command== "1");
}    
void com_ser03_0x04(String command){
    wifi_connected = bool(command== "1");
}    
void com_ser03_0x05(String command){
    bt_connected = bool(command== "1");
}    

void com_ser03_0x06(String command){
    ha_connected = bool(command== "1");
}    


