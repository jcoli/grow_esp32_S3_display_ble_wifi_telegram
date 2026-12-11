/**
Version: 1a
Tecnocoli - 04/2026
jcoli - Jeferson Coli - jcoli@tecnocoli.com.br
STM32F407VET6 - Grown
**/

#include "service_09_ser.h"




void on_service_09_ser(String line_in){
    
    split_msg_5(line_in);
    // int i = toHexc(retMsg5[2]);
    int i = (retMsg5[2]).toInt();
    // Serial.println("");
    switch (i) {
        case 0x00:
            // Serial.println("com_0x09_0x00");
            // com_0x09_0x00(line_in);
            break;
        case 0x01:
            // Serial.println("com_0x09_0x01");
            // com_0x09_0x01(line_in);
            break;       
         case 0x02:
            Serial.println("com_0x09_0x02");
            com_0x09_0x02(line_in);
            break;           
        case 0x03:
            Serial.println("com_0x09_0x03 ");
            com_0x09_0x03(line_in);
            break;
        case 0x09:
            Serial.println("com_0x09_0x09 ");
            com_0x09_0x09(line_in);
            break;    
    }
}

void com_0x09_0x02(String line_in){
    setup_rtc(line_in);
    Serial.println("SETUP RTC");
}

void com_0x09_0x03(String line_in){ 
   bleActivity();
}

void com_0x09_0x09(String line_in){
    setup_rtc(line_in);
    Serial.println("SETUP RTC");
}

void setup_rtc(String msg){
  split_msg_10(msg); 
  Serial.println("setup rtc");
  Serial.println(retMsg10[3]);
  Serial.println(retMsg10[4]);
  Serial.println(retMsg10[5]);
  Serial.println(retMsg10[6]);
  Serial.println(retMsg10[7]);
  Serial.println(retMsg10[8]);

  dateTimeActual = String(retMsg10[3].toInt()) + "," + // ano
                   String(retMsg10[4].toInt()) + "," +  // mês (0-11 → +1)
                   String(retMsg10[5].toInt()) + "," +     // dia (1-31)
                   String(retMsg10[6].toInt()) + "," +
                   String(retMsg10[7].toInt()) + "," ;
  current_data.datetime_day_eez    = (retMsg10[5].toInt());
  current_data.datetime_month_eez  = (retMsg10[4].toInt());
  current_data.datetime_year_eez   = (retMsg10[3].toInt());
  current_data.datetime_hour_eez   = (retMsg10[6].toInt());
  current_data.datetime_minute_eez = (retMsg10[7].toInt());
  Display::update();                 
 
 
// Serial.println(dateTimeActual);
//   Serial.printf("%02d:%02d\n", hours, minutes);
}