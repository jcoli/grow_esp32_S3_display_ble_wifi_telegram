/**
Version: 0a
Tecnocoli - 08/2024
jcoli - Jeferson Coli - jcoli@tecnocoli.com.br    
STM32F103C8 - Grow Sensors
**/

#include "service_01_ser.h"




void on_service_01_ser(String line_in){
    split_msg_5(line_in);
    
    int i = (retMsg5[2]).toInt();

    // Serial.print("Receive Service 1: ");
    // Serial.print(line_in);
    // Serial.print(" ------------  ");
    // Serial.println(i);

     switch (i) {
        case 0x00:
            // Serial.println("Status Temp Ext 0x03 0x00");
            com_ser01_0x00(retMsg5[3].toInt()); 
            break;
        case 0x01:
            // Serial.println("Status Temp int 0x03 0x01");
            com_ser01_0x01(retMsg5[3].toInt());
            break;    
        case 0x02:
            // Serial.println("Status Hum Ext 0x03 0x02");
            com_ser01_0x02(retMsg5[3].toInt());
            break;
        case 0x03:
            // Serial.println("Status Hum Ext 0x03 0x03");
            com_ser01_0x03(retMsg5[3].toInt());
            break;    
        case 0x04:
            // Serial.println("Status C02 Ext 0x03 0x04");
            com_ser01_0x04(retMsg5[3].toInt());
            break;    
        case 0x05:
            // Serial.println("Status C02 int 0x03 0x05");
            com_ser01_0x05(retMsg5[3].toInt());
            break;    
        case 0x06:
            // Serial.println("Status Fan desum 0x03 0x06");
            com_ser01_0x06(retMsg5[3].toInt());
            break;    
        case 0x07:
            // Serial.println("Status Fan1 0x03 0x07");
            com_ser01_0x07(retMsg5[3].toInt());
            break;    
        case 0x08:
            // Serial.println("Status Fan2 0x03 0x08");
            com_ser01_0x08(retMsg5[3].toInt());
            break;    
        case 0x09:
            // Serial.println("Status Light 0x03 0x09");
            com_ser01_0x09(retMsg5[3].toInt());
            break;    
        case 0x0A:
            // Serial.println("Status Fan Peltier Insu 0x03 0x0A");
            com_ser01_0x0A(retMsg5[3].toInt());
            break;    
        case 0x0B:
            // Serial.println("Status Fan Peltier Desum 0x03 0x0B");
            com_ser01_0x0B(retMsg5[3].toInt());
            break;    
        case 0x0C:
            // Serial.println("Status Light 0x03 0x0C");
            com_ser01_0x0C(retMsg5[3].toInt());
            break;
        case 0x0D:
            // Serial.println("Status Door 0x03 0x0D");
            com_ser01_0x0D(retMsg5[3].toInt());
            break;       
        case 0x0E:
            // Serial.println("Status Water Level irrigation 0x03 0x0E");
            com_ser01_0x0E(retMsg5[3].toInt());
            break;
        case 0x0F:
            // Serial.println("Status Water Level Hum 0x03 0x0F");
            com_ser01_0x0F(retMsg5[3].toInt());
            break;         
        case 0x10:
            // Serial.println("Status Fan Petier 0x03 0x10");
            com_ser01_0x10(retMsg5[3].toInt());
            break;
        case 0x11:
            // Serial.println("Status Fan Petier 0x03 0x11");
            com_ser01_0x11(retMsg5[3].toInt());
            break;
        case 0x12:
            // Serial.println("Status Pump Desum 0x03 0x12");
            com_ser01_0x12(retMsg5[3].toInt());
            break;
        case 0x13:
            // Serial.println("Status Pump Insu 0x03 0x13");
            com_ser01_0x13(retMsg5[3].toInt());
            break;
        case 0x14:
            // Serial.println("Status Pump Insu 0x03 0x13");
            com_ser01_0x14(retMsg5[3].toInt());
            break;    
        case 0x15:
            // Serial.println("Status Pump Insu 0x03 0x13");
            com_ser01_0x15(retMsg5[3].toInt());
            break;    
        case 0x16:
            // Serial.println("Status Pump Insu 0x03 0x13");
            com_ser01_0x16(retMsg5[3].toInt());
            break;    
        case 0x17:
            // Serial.println("Status Pump Insu 0x03 0x13");
            com_ser01_0x17(retMsg5[3].toInt());
            break;    
        case 0x18:
            // Serial.println("Status Pump Insu 0x03 0x13");
            com_ser01_0x18(retMsg5[3].toInt());
            break;    
        case 0x19:
            // Serial.println("Status Pump Insu 0x03 0x13");
            com_ser01_0x19(retMsg5[3].toInt());
            break;    
        case 0x1A:
            // Serial.println("Status Pump Insu 0x03 0x13");
            com_ser01_0x1A(retMsg5[3].toInt());
            break;    
        case 0x1B:
            // Serial.println("Status Pump Insu 0x03 0x13");
            com_ser01_0x1B(retMsg5[3].toInt());
            break;    
        case 0x1C:
            // Serial.println("Status Pump Insu 0x03 0x13");
            com_ser01_0x1C(retMsg5[3].toInt());
            break;    
        case 0x1D:
            // Serial.println("Status Pump Insu 0x03 0x13");
            com_ser01_0x1D(retMsg5[3].toInt());
            break;    
        case 0x1E:
            // Serial.println("Status Pump Insu 0x03 0x13");
            com_ser01_0x1E(retMsg5[3].toInt());
            break;    
        case 0x1F:
            // Serial.println("Status Pump Insu 0x03 0x13");
            com_ser01_0x1F(retMsg5[3].toInt());
            break;    
        case 0x20:
            // Serial.println("Status Pump Insu 0x03 0x13");
            com_ser01_0x20(retMsg5[3].toInt());
            break;    
        case 0x21:
            // Serial.println("Status Pump Insu 0x03 0x13");
            com_ser01_0x21(retMsg5[3].toInt());
            break;    
        case 0x22:
            // Serial.println("Status Pump Insu 0x03 0x13");
            com_ser01_0x22(retMsg5[3].toInt());
            break;    
        case 0x23:
            // Serial.println("Status Pump Insu 0x03 0x13");
            com_ser01_0x23(retMsg5[3].toInt());
            break;    
        case 0x24:
            // Serial.println("Status Pump Insu 0x03 0x13");
            com_ser01_0x24(retMsg5[3].toInt());
            break;    
        case 0x25:
            // Serial.println("Status Pump Insu 0x03 0x13");
            com_ser01_0x25(retMsg5[3].toInt());
            break;    
        case 0x26:
            // Serial.println("Status Pump Insu 0x03 0x13");
            com_ser01_0x26(retMsg5[3].toInt());
            break;    
        case 0x27:
            // Serial.println("Status Pump Insu 0x03 0x13");
            com_ser01_0x27(retMsg5[3].toInt());
            break;    
        case 0x28:
            // Serial.println("Status Pump Insu 0x03 0x13");
            com_ser01_0x28(retMsg5[3].toInt());
            break;    
        case 0x29:
            // Serial.println("Status Pump Insu 0x03 0x13");
            com_ser01_0x29(retMsg5[3].toInt());
            break;    
        case 0x2A:
            // Serial.println("Status Pump Insu 0x03 0x13");
            com_ser01_0x2A(retMsg5[3].toInt());
            break;    
        case 0x2B:
            // Serial.println("Status Pump Insu 0x03 0x13");
            com_ser01_0x2B(retMsg5[3].toInt());
            break;    
        case 0x2C:
            // Serial.println("Status Pump Insu 0x03 0x13");
            com_ser01_0x2C(retMsg5[3].toInt());
            break;    
        case 0x2D:
            // Serial.println("Status Pump Insu 0x03 0x13");
            com_ser01_0x2D(retMsg5[3].toInt());
            break;            
         case 0x2E:
            // Serial.println("Status Pump Insu 0x03 0x13");
            com_ser01_0x2E(retMsg5[3].toInt());
            break;            
        case 0x2F:
            // Serial.println("Status Pump Insu 0x03 0x13");
            com_ser01_0x2F(retMsg5[3].toInt());
            break;            
        case 0x30:
            // Serial.println("Status Pump Insu 0x03 0x13");
            com_ser01_0x30(retMsg5[3].toInt());
            break;            
        case 0x31:
            // Serial.print(" 0x01 0x31 : ");
            // Serial.print(retMsg5[3]);
            // Serial.print(".");
            // Serial.println(retMsg5[3].toInt());
            // int vpd = (int)(retMsg5[3].toFloat()*100);
            com_ser01_0x31(retMsg5[3]);
            break;        

        case 0x32:
            // Serial.print("0x01 0x32 : ");
            // Serial.print(retMsg5[3]);
            // Serial.print(".");
            // Serial.println(retMsg5[3].toInt());
            com_ser01_0x32(retMsg5[3]);
            break;       
        
        case 0x33:
            // Serial.print("0x01 0x32 : ");
            // Serial.print(retMsg5[3]);
            // Serial.print(".");
            // Serial.println(retMsg5[3].toInt());
            com_ser01_0x33(retMsg5[3].toInt());
            break;       
        
        case 0x34:
            // Serial.print("0x01 0x32 : ");
            // Serial.print(retMsg5[3]);
            // Serial.print(".");
            // Serial.println(retMsg5[3].toInt());
            com_ser01_0x34(retMsg5[3].toInt());
            break;           
     }
   
}



void com_ser01_0x00(int command){
    // Serial.println("serv 01 - 00");
    temp_int_max_stp = command;    
}

void com_ser01_0x01(int command){
    // Serial.println("serv 01 - 01");
    temp_int_min_stp = command;
}

void com_ser01_0x02(int command){
    // Serial.println("serv 01 - 02");
    hum_int_max_stp = command;
}

void com_ser01_0x03(int command){
    // Serial.println("serv 01 - 03");
    hum_int_min_stp = command;    
}

void com_ser01_0x04(int command){
    // Serial.println("serv 01 - 04");
    soil_hum_max_stp = command;
}

void com_ser01_0x05(int command){
    // Serial.println("serv 01 - 05");
    soil_hum_min_stp = command;
}

void com_ser01_0x06(int command){
    // Serial.println("serv 01 - 06");
    light_hr_on_stp  = command;
}

void com_ser01_0x07(int command){
    // Serial.println("serv 01 - 07");
    light_min_on_stp = command;
}

void com_ser01_0x08(int command){
    // Serial.println("serv 01 - 08");
    light_hr_off_stp = command;
}

void com_ser01_0x09(int command){
    // Serial.println("serv 01 - 09");
    light_min_off_stp = command;
}

void com_ser01_0x0A(int command){
    // Serial.println("serv 01 - 0A");
    pump_hr_irr_on_stp = command;
}

void com_ser01_0x0B(int command){
    // Serial.println("serv 01 - 0B");
    pump_min_irr_on_stp = command;
}

void com_ser01_0x0C(int command){
    // Serial.println("serv 01 - 0C");
    pump_hr_irr_off_stp = command;
}

void com_ser01_0x0D(int command){
    // Serial.println("serv 01 - 0D");
    pump_min_irr_off_stp = command;    
}

void com_ser01_0x0E(int command){
    // Serial.println("serv 01 - 0E");
    irr_interval_stp = command;
}

void com_ser01_0x0F(int command){
    // Serial.println("serv 01 - 0F");
    irr_time_stp = command;
}

void com_ser01_0x10(int command){
    // Serial.print("serv 01 - 10: ");
    // Serial.println(command);
    irr_1_hr_stp = command;
}

void com_ser01_0x11(int command){
    // Serial.print("serv 01 - 11: ");
    // Serial.println(command);
    irr_1_min_stp = command;    
}

void com_ser01_0x12(int command){
    // Serial.print("serv 01 - 12: ");
    // Serial.println(command);
    irr_2_hr_stp = command;    
}

void com_ser01_0x13(int command){
    // Serial.print("serv 01 - 13: ");
    // Serial.println(command);
    irr_2_min_stp = command;    
}

void com_ser01_0x14(int command){
    // Serial.println("serv 01 - 11");
    light_pwm_stp = command;    
}

void com_ser01_0x15(int command){
    // Serial.println("serv 01 - 11");
    fan1_inf_pwm_stp = command;    
}

void com_ser01_0x16(int command){
    // Serial.println("serv 01 - 16");
    fan2_inf_pwm_stp = command;
}

void com_ser01_0x17(int command){
    // Serial.println("serv 01 - 17");
    fan3_inf_pwm_stp = command;
}

void com_ser01_0x18(int command){
    // Serial.println("serv 01 - 18");
    fan1_inf_pwm_light_stp = command;
}

void com_ser01_0x19(int command){
    // Serial.println("serv 01 - 19");
   fan2_inf_pwm_light_stp = command;
}

void com_ser01_0x1A(int command){
    // Serial.println("serv 01 - 1A");
    fan3_inf_pwm_light_stp = command;
}

void com_ser01_0x1B(int command){
    // Serial.println("serv 01 - 1B");
    pump1_irr_on_stp = command;
}

void com_ser01_0x1C(int command){
    // Serial.println("serv 01 - 1C");
    hum_int_on_stp = command;
}

void com_ser01_0x1D(int command){
    // Serial.println("serv 01 - 1D");
    relay_1_on_hr_stp = command;
}

void com_ser01_0x1E(int command){
    // Serial.println("serv 01 - 1E");
    relay_1_on_min_stp = command;
}

void com_ser01_0x1F(int command){
    // Serial.println("serv 01 - 1F");
    relay_1_off_hr_stp = command;
}

void com_ser01_0x20(int command){
    // Serial.println("serv 01 - 20");
    relay_1_off_min_stp = command;    
}

void com_ser01_0x21(int command){
    // Serial.println("serv 01 - 21");
    relay_2_on_hr_stp = command;
}

void com_ser01_0x22(int command){
    // Serial.println("serv 01 - 22");
    relay_2_on_min_stp = command;    
}

void com_ser01_0x23(int command){
    // Serial.println("serv 01 - 23");
    relay_2_off_hr_stp = command;
}

void com_ser01_0x24(int command){
    // Serial.println("serv 01 - 24");
    relay_2_off_min_stp = command;
}

void com_ser01_0x25(int command){
    // Serial.println("serv 01 - 25");
    relay_3_on_hr_stp = command;
}

void com_ser01_0x26(int command){
    // Serial.println("serv 01 - 26");
    relay_3_on_min_stp= command;
}

void com_ser01_0x27(int command){
    // Serial.println("serv 01 - 27");
    relay_3_off_hr_stp = command;
}

void com_ser01_0x28(int command){
    // Serial.println("serv 01 - 28");
    relay_3_off_min_stp = command;
}

void com_ser01_0x29(int command){
    // Serial.println("serv 01 - 29");
    relay_4_on_hr_stp = command;
}

void com_ser01_0x2A(int command){
    // Serial.println("serv 01 - 2A");
    relay_4_on_min_stp = command;
}

void com_ser01_0x2B(int command){
    // Serial.println("serv 01 - 2B");
    relay_4_off_hr_stp = command;
}

void com_ser01_0x2C(int command){
    // Serial.println("serv 01 - 2C");
    relay_4_off_min_stp = command;
}

void com_ser01_0x2D(int command){
    // Serial.println("serv 01 - 2D");
   relay_1_red_stp = command;
}

void com_ser01_0x2E(int command){
    // Serial.println("serv 01 - 2E");
    relay_2_red_stp = command;
}

void com_ser01_0x2F(int command){
    // Serial.println("serv 01 - 2F");
    relay_3_red_stp = command;
}

void com_ser01_0x30(int command){
    // Serial.println("serv 01 - 30");
    relay_4_red_stp = command;
}

void com_ser01_0x31(String command){
    Serial.print("serv 01 - 31: ");
    Serial.println(command);
    vpd_int_max_stp = (int)(command.toFloat()*100);;
}

void com_ser01_0x32(String command){
    // Serial.print("serv 01 - 32: ");
    // Serial.println(command);

    vpd_int_min_stp = (int)(command.toFloat()*100);
}

void com_ser01_0x33(int command){
    // Serial.print("serv 01 - 33: ");
    // Serial.println(command);

    co2_max_stp = command;
}

void com_ser01_0x34(int command){
    // Serial.print("serv 01 - 33: ");
    // Serial.println(command);

    co2_min_stp = command;
}


