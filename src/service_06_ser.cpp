/**
Version: 0a
Tecnocoli - 08/2024
jcoli - Jeferson Coli - jcoli@tecnocoli.com.br    
STM32F103C8 - Grow Sensors
**/

#include "service_06_ser.h"

void on_service_06_ser(String line_in){ 
    split_msg_5(line_in);
    // int i = toHexc(retMsg5[2]);
    int i = (retMsg5[2]).toInt();

    switch (i) {
        case 0x00:
            // Serial.println("on/off 0x04 0x00 Fan Desum");
            com_ser6_0x00(retMsg5[3]);
            break;
        case 0x01:
            // Serial.println("on/off 0x04 0x00 Fan Desum");
            com_ser6_0x01(retMsg5[3]);
            break;  
        case 0x02:
            // Serial.println("on/off 0x04 0x00 Fan Desum");
            com_ser6_0x02(retMsg5[3]);
            break;         
    }
} 

void com_ser6_0x00(String command){     
    // Serial.println("com_ser6_0x00");
    wifi_enabled = true;
    initWiFi();

}    

void com_ser6_0x01(String command){     
    // Serial.println("com_ser6_0x01");
    bt_enabled = true;
    initBLE();

}    

void com_ser6_0x02(String command){     
    // Serial.println("com_ser6_0x02");
    ha_enabled = true;
    mqtt_begin();
    delay(1500);
    mqttInit();

}    

