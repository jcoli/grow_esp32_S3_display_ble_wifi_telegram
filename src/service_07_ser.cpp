/**
Version: 0a
Tecnocoli - 08/2024
jcoli - Jeferson Coli - jcoli@tecnocoli.com.br    
STM32F103C8 - Grow Sensors
**/

#include "service_07_ser.h"


void on_service_07_ser(String line_in){
   // Serial.println("Serv 7");
   split_msg_5(line_in);
   //  int i = toHexc(retMsg5[2]);
    int i = (retMsg5[2]).toInt();
   // Serial.println(line_in);
   // Serial.println(i);
    switch (i) {
        case 0x00:
            com_ser7_0x00(retMsg5[3]);      
            break;
         case 0x01:
            com_ser7_0x01(retMsg5[3]);      
            break;   
         case 0x02:
            com_ser7_0x02(retMsg5[3]);      
            break;      
         case 0x03: 
            com_ser7_0x03(retMsg5[3]);      
            break;
         case 0x04:
            com_ser7_0x04(retMsg5[3]);      
            break;
         case 0x05:
            com_ser7_0x05(retMsg5[3]);      
            break;
         case 0x06:
            com_ser7_0x06(retMsg5[3]);      
            break;
         case 0x07:
            com_ser7_0x07(retMsg5[3]);      
            break;
         case 0x08:
            com_ser7_0x08(retMsg5[3]);      
            break;
         case 0x09:
            com_ser7_0x09(retMsg5[3]);     
    // Serial.println(line_in);
    // Serial.println(i);
            break;
         case 0x0A:
            com_ser7_0x0A(retMsg5[3]);      
            break;
         case 0x0B:
            com_ser7_0x0B(retMsg5[3]);      
            break;
          case 0x0C:
            com_ser7_0x0C(retMsg5[3]);      
            break;   
          
    }
}

 void com_ser7_0x00(String command){
    ssid_name = command;  
 }    

 void com_ser7_0x01(String command){   
    ssid_pwd = command;
 }    

 void com_ser7_0x02(String command){     
    ipaddress = command;
 }    

 void com_ser7_0x03(String command){
    gateway = command;
 }    

 void com_ser7_0x04(String command){
    subnet = command;
 }    

 void com_ser7_0x05(String command){ 
    ha_ip = command;
 }    

 void com_ser7_0x06(String command){  
    ha_user = command;
 }    

 void com_ser7_0x07(String command){   
    ha_pwd = command;
 }    

 void com_ser7_0x08(String command){   
    ha_device_name = command;
 }    

 void com_ser7_0x09(String command){   
    owner_name = command;
 }    

 void com_ser7_0x0A(String command){   
    user_name = command;
 }    

 void com_ser7_0x0B(String command){     
    user_pwd = command;
 }  

 void com_ser7_0x0C(String command){     
    bt_name = command;
   //  Serial.println("=================================================");
   //  Serial.print("BT_NAME: ");
   //  Serial.println(bt_name);
 }  

  