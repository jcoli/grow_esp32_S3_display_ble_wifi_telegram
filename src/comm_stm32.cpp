/**
Version: 0c
Tecnocoli - 02/2026
jcoli - Jeferson Coli - jcoli@tecnocoli.com.br
ESP32 - Grown
**/

#include "comm_stm32.h"


void on_ser_comm(String line_in){

    // forwardToBLE(line2);
    // Serial.print("on_ser_comm: ");
    // Serial.println(line_in); 
    // int i;
    // // Serial.println("substring: "+line_in.substring(0,4));
    // if (line_in.substring(0,4)!="0x06"){
      forwardToBLE(line2);
      on_service_comm(line_in);
      Display::update();
    // }else{
    //   split_msg_5(line_in);
    //   i = toHexc(retMsg5[0]);
    //  switch (i) {  

    //     case 6:
    //       Serial.println("esp - case 6");
    //       com_ser6_0x06(line_in);
    //       break;    
    //  }  
    // }
    
     

}







void on_service_comm(String line_in){
    int i;
        
    split_msg_5(line_in);
    i = toHexc(retMsg5[1]);
    // Serial.print("on_service_comm: ");
    // Serial.println(i);
    
    switch (i) {
        case 0:
          // Serial.println("esp- case 0"); 
          on_service_00_ser(line_in);
          break;
        case 1:
          // Serial.println("esp - case 1");
          on_service_01_ser(line_in);
          break;
        case 2:
          // Serial.println("esp - case 2");
          on_service_02_ser(line_in);
          break;
        case 3:
          // Serial.println("esp - case 3");
          on_service_03_ser(line_in);
          break;
        case 4:
          // Serial.println("esp - case 4");
          on_service_04_ser(line_in);
          break;
        case 5:
          // Serial.println("esp - case 5");
          on_service_05_ser(line_in);
          break;  
        case 6:
          // Serial.println("esp - case 6");
          on_service_06_ser(line_in);
          break;    
        case 7:
          // Serial.println("esp - case 7");
          on_service_07_ser(line_in);
          break;    
        case 8:
          // Serial.println("esp - case 8"); 
          // service_0x08_ser(line_in);
          break;     
        case 9:
          Serial.println("esp - case 9"); 
          on_service_09_ser(line_in);
          break;   
          
    }    
}
   