
/**
Version: 0c
Tecnocoli - 02/2026
jcoli - Jeferson Coli - jcoli@tecnocoli.com.br
ESP32 - Grown
**/

#include "mqtt_control.h"

extern byte mac[6];
extern IPAddress broker_ip;

WiFiClient wifiClient1;

HADevice device;
HAMqtt mqtt(wifiClient1, device, 50);

 

String macStr = "humHevel1H"+String(mac[5], HEX) + String(mac[4], HEX) + String(mac[3], HEX) + String(mac[2], HEX) + String(mac[1], HEX) + String(mac[0], HEX);

String hum_level_h = "humHevel1H"+macStr;
String hum_level_l = "humHevel1L"+macStr;
String irrig_level_l = "irrigHevel1L"+macStr;
String irrig_level_ll = "irrigHevel1LL"+macStr;
String fert_level_l = "fertgHevel1L"+macStr;
String fert_level_ll = "fertgHevel1LL"+macStr;
String bt_connect = "btConnected"+macStr;
String wifi_connect = "wiFiConnect"+macStr;
String ha_connect = "haConnected"+macStr;

String switchfan1 = "switchFan1"+macStr;
String switchfan2 = "switchFan2"+macStr;
String switchfan3 = "switchFan3"+macStr;
String switchlight1 = "switchLight1"+macStr;
String switchlight2 = "switchLight2"+macStr;
String switchirrig1 = "switchIrrig1"+macStr;
String switchirrig2 = "switchIrrig2"+macStr;
String switchhum1 = "switchHum1"+macStr;
String switchhum2 = "switchHum2"+macStr;
String switchdehum1 = "switchDeHum1"+macStr;
String switchdehum2 = "switchDeHum2"+macStr;
String switchrelay1 = "switchRelay1"+macStr;
String switchrelay2 = "switchRelay2"+macStr;
String switchrelay3 = "switchRelay3"+macStr;
String switchrelay4 = "switchRelay4"+macStr;
String switchrelay5 = "switchRelay5"+macStr;
String switchrelay6 = "switchRelay6"+macStr;
String fan1pwm = "fan1Pwm"+macStr;
String fan2pwm = "fan2Pwm"+macStr;
String fan3pwm = "fan3Pwm"+macStr;
String light1pwm = "light1Pwm"+macStr;
String light2pwm = "light2Pwm"+macStr;
String co2ext = "CO2Ext"+macStr;
String co2int = "CO2Int"+macStr;
String tempext = "tempExt"+macStr;
String tempint = "tempInt"+macStr;
String humext = "humExt"+macStr;
String humint = "humInt"+macStr;
String soilhum1 = "soilHum1"+macStr;
String soilhum2 = "soilHum2"+macStr;
String soilhum3 = "soilHum3"+macStr;

HABinarySensor hum1LevelH(hum_level_h.c_str());
HABinarySensor hum1LevelL(hum_level_l.c_str());
HABinarySensor irrig1LevelL(irrig_level_l.c_str());
HABinarySensor irrig1LevelLL(irrig_level_ll.c_str());
HABinarySensor fert1LevelL(fert_level_l.c_str());
HABinarySensor fert1LevelLL(fert_level_ll.c_str());
HABinarySensor btConnected(bt_connect.c_str());
HABinarySensor wifiConnect(wifi_connect.c_str());
HABinarySensor haConnected(ha_connect.c_str());

HASwitch switchFan1(switchfan1.c_str());
HASwitch switchFan2(switchfan2.c_str());
HASwitch switchFan3(switchfan3.c_str());
HASwitch switchLight1(switchlight1.c_str());
HASwitch switchLight2(switchlight2.c_str());
HASwitch switchIrrig1(switchirrig1.c_str());
HASwitch switchIrrig2(switchirrig2.c_str());
HASwitch switchHum1(switchhum1.c_str());
HASwitch switchHum2(switchhum2.c_str());
HASwitch switchDeHum1(switchdehum1.c_str());
HASwitch switchDeHum2(switchdehum2.c_str());
HASwitch switchRelay1(switchrelay1.c_str());
HASwitch switchRelay2(switchrelay2.c_str());
HASwitch switchRelay3(switchrelay3.c_str());
HASwitch switchRelay4(switchrelay4.c_str());
HASwitch switchRelay5(switchrelay5.c_str());
HASwitch switchRelay6(switchrelay6.c_str()); 

HANumber fan1Pwm(fan1pwm.c_str());
HANumber fan2Pwm(fan2pwm.c_str());
HANumber fan3Pwm(fan3pwm.c_str());
HANumber light1Pwm(light1pwm.c_str());
HANumber light2Pwm(light2pwm.c_str());

HASensorNumber co2Ext(co2ext.c_str(), HASensorNumber::PrecisionP1);
HASensorNumber co2Int(co2int.c_str(), HASensorNumber::PrecisionP1);
HASensorNumber tempExt(tempext.c_str(), HASensorNumber::PrecisionP1);
HASensorNumber tempInt(tempint.c_str(), HASensorNumber::PrecisionP1);
HASensorNumber humExt(humext.c_str(), HASensorNumber::PrecisionP1);
HASensorNumber humInt(humint.c_str(), HASensorNumber::PrecisionP1);
HASensorNumber soilHum1(soilhum1.c_str(), HASensorNumber::PrecisionP1);
HASensorNumber soilHum2(soilhum2.c_str(), HASensorNumber::PrecisionP1);
HASensorNumber soilHum3(soilhum3.c_str(), HASensorNumber::PrecisionP1);



void handleMQTTLoop(){
    if (millis() - loopDelay_mqtt > TIMER_MQTT){
        loopDelay_mqtt = millis();
        if (ha_connected){
            mqtt_loop();
        }
    }  

    if (millis() - loopDelay_send_mqtt > TIMER_SEND_MQTT){
        loopDelay_send_mqtt = millis();
        // Serial.println("TIMER_SEND_MQTT");
        
        if (ha_connected){ 
            sendHaStatus(ha_connected);
            mqtt_update();
            Serial.println("MQTT UPDATE");
        }else{
            Serial.println("MQTT UPDATE Disconected");
            if (mqttInit()){
                sendHaStatus(ha_connected);
            }else{
                sendHaStatus(ha_connected);
            }
            
        }
    }  
}

bool mqttInit(){
   

    
    delay(1000);
    if (ha_enabled){
            Serial.println("mqttInit()");
            Serial.println(ha_ip.c_str());
            Serial.println(ha_user);
            Serial.println(ha_pwd);
            // broker_ip = ha_ip.c_str(); 
            if (wifi_connected){
                if (mqtt.begin(ha_ip.c_str(), ha_user.c_str(), ha_pwd.c_str())){
                // if (mqtt.begin(broker_ip, ha_user.c_str(), ha_pwd.c_str())){
                    Serial.println("Connected to MQTT broker");
                    ha_connected = true;
                    sendHaStatus(ha_connected);
                    return true;
                } else {
                    Serial.println("Could not connect to MQTT broker");
                    ha_connected = false;
                    sendHaStatus(ha_connected);
                    return false;
                }
                
                delay(500); 
            } else {
                Serial.println("Wifi not connect - broker");
                return false;
            }
    }
    return false;
}

void mqtt_loop(){
    // if (mqtt.isConnected()){
    if (ha_connected && ha_enabled){
        // Serial.println("Mqtt Loop");
        //   mqtt_connected = true;
          mqtt.loop();
     }else{
        // Serial.println("Mqtt Loop disconected");
          ha_connected = false;
          if (ha_enabled){
                if (mqtt.begin(mqtt.begin(ha_ip.c_str(), ha_user.c_str(), ha_pwd.c_str()))==true){
                    ha_connected = true;
                    sendHaStatus(ha_connected);
                    mqtt.loop();
                }else{
                    sendHaStatus(ha_connected);
                }
                int status=mqtt.begin(ha_ip.c_str(), ha_user.c_str(), ha_pwd.c_str());
                //   Serial.print("Broker: ");
                Serial.println(status);
                //   Serial.println("Mqtt Reconect");
                //   mqtt.loop();
          }
          
    }
    

}

void mqtt_begin(){
    Serial.println("MQTT Begin");
    if (ha_enabled){
    
            WiFi.macAddress(mac);
            for (int i = 0; i<6; i++ ){ 
                Serial.print(mac[i], HEX);
                Serial.print(":");
            }
            Serial.println(" - mac");

            device.setUniqueId(mac, 6);
            device.setName(ha_device_name.c_str());
            device.setSoftwareVersion(version);
            device.setManufacturer(manufacturer.c_str());
            device.setModel(model.c_str());
            device.enableSharedAvailability();

            hum1LevelH.setName("Nivel Hum H");
            hum1LevelH.setIcon("mdi:water-alert");

            hum1LevelL.setName("Nivel Hum L");
            hum1LevelL.setIcon("mdi:water-alert");

            irrig1LevelL.setName("Nivel Irrig L");
            irrig1LevelL.setIcon("mdi:water-alert");

            irrig1LevelLL.setName("Nivel Irrig LL");
            irrig1LevelLL.setIcon("mdi:water-alert");

            fert1LevelL.setName("Nivel Fert L");
            fert1LevelL.setIcon("mdi:water-alert");

            fert1LevelLL.setName("Nivel Fert LL");
            fert1LevelLL.setIcon("mdi:water-alert");

            btConnected.setName("BlueTooth");
            btConnected.setIcon("mdi:bluetooth");

            haConnected.setName("Home Assitant");
            haConnected.setIcon("mdi:home-assistant");

            wifiConnect.setName("Home Assitant");
            wifiConnect.setIcon("mdi:wifi");

            tempInt.setName("Temp Intern");
            tempInt.setUnitOfMeasurement("°C");

            tempExt.setName("Temp Extern");
            tempExt.setUnitOfMeasurement("°C");

            humInt.setName("Hum Intern");
            humInt.setUnitOfMeasurement("%");

            humExt.setName("Hum Extern");
            humExt.setUnitOfMeasurement("%");

            soilHum1.setName("Soil Hum 1");
            soilHum1.setUnitOfMeasurement("%");

            soilHum2.setName("Soil Hum 2");
            soilHum2.setUnitOfMeasurement("%");

            soilHum3.setName("Soil Hum 3");
            soilHum3.setUnitOfMeasurement("%");

            co2Ext.setName("C02 Extern");
            co2Ext.setUnitOfMeasurement("ppm");
            
            co2Int.setName("C02 Intern");
            co2Int.setUnitOfMeasurement("ppm");

            switchFan1.setName("Fan 1");
            switchFan1.onCommand(on_fan1);
            switchFan1.setIcon("mdi:fan"); 
            switchFan1.setState(fan1_inf_on);  

            switchFan2.setName("Fan 2");
            switchFan2.onCommand(on_fan2);
            switchFan2.setIcon("mdi:fan"); 
            switchFan2.setState(fan2_inf_on);  

            switchFan3.setName("Fan 3");
            switchFan3.onCommand(on_fan3);
            switchFan3.setIcon("mdi:fan"); 
            switchFan3.setState(fan3_inf_on); 
            
            switchLight1.setName("Light 1");
            switchLight1.onCommand(on_light1);
            switchLight1.setIcon("mdi:led-on"); 
            switchLight1.setState(light1_on);  

            switchLight2.setName("Light 2");
            switchLight2.onCommand(on_light2);
            switchLight2.setIcon("mdi:led-on"); 
            switchLight2.setState(light2_on);  

            switchHum1.setName("Umidificador 1");
            switchHum1.onCommand(on_hum_1);
            switchHum1.setIcon("mdi:power-plug");
            switchHum1.setState(hum_1_on);

            switchHum2.setName("Umidificador 2");
            switchHum2.onCommand(on_hum_2);
            switchHum2.setIcon("mdi:power-plug");
            switchHum2.setState(hum_2_on);

            switchDeHum1.setName("Desumidificador 1");
            switchDeHum1.onCommand(on_dehum_1);
            switchDeHum1.setIcon("mdi:power-plug");
            switchDeHum1.setState(dehum_1_on);

            switchDeHum2.setName("Desumidificador 2");
            switchDeHum2.onCommand(on_dehum_2);
            switchDeHum2.setIcon("mdi:power-plug");
            switchDeHum2.setState(dehum_2_on);

            switchIrrig1.setName("Irrigação 1");
            switchIrrig1.onCommand(on_irrig_1);
            switchIrrig1.setIcon("mdi:power-plug");
            switchIrrig1.setState(pump1_irr_on);

            switchIrrig2.setName("Irrigação 2");
            switchIrrig2.onCommand(on_irrig_2);
            switchIrrig2.setIcon("mdi:power-plug");
            switchIrrig2.setState(pump2_irr_on);

            switchRelay1.setName("Rele 1");
            switchRelay1.onCommand(on_relay1);
            switchRelay1.setIcon("mdi:power-plug");
            switchRelay1.setState(relay_1_on);

            switchRelay2.setName("Rele 2"); 

            switchRelay2.onCommand(on_relay2);
            switchRelay2.setIcon("mdi:power-plug");
            switchRelay2.setState(relay_2_on);

            switchRelay3.setName("Rele 3");
            switchRelay3.onCommand(on_relay3);
            switchRelay3.setIcon("mdi:power-plug");
            switchRelay3.setState(relay_3_on);

            switchRelay4.setName("Rele 4");
            switchRelay4.onCommand(on_relay4);
            switchRelay4.setIcon("mdi:power-plug");
            switchRelay4.setState(relay_4_on);

            switchRelay5.setName("Rele 5");
            switchRelay5.onCommand(on_relay5);
            switchRelay5.setIcon("mdi:power-plug");
            switchRelay5.setState(relay_5_on);

            switchRelay6.setName("Rele 6");
            switchRelay6.onCommand(on_relay6);
            switchRelay6.setIcon("mdi:power-plug");
            switchRelay6.setState(relay_6_on);

            fan1Pwm.setName("Fan 1 PWM");
            fan1Pwm.onCommand(on_fan1_slider);
            fan1Pwm.setIcon("mdi:fan"); 
            fan1Pwm.setUnitOfMeasurement("%");

            fan2Pwm.setName("Fan 2 PWM");
            fan2Pwm.onCommand(on_fan2_slider);
            fan2Pwm.setIcon("mdi:fan"); 
            fan2Pwm.setUnitOfMeasurement("%");

            fan3Pwm.setName("Fan 3 PWM");
            fan3Pwm.onCommand(on_fan3_slider);
            fan3Pwm.setIcon("mdi:fan"); 
            fan3Pwm.setUnitOfMeasurement("%");

            light1Pwm.setName("Light 1 PWM");
            light1Pwm.onCommand(on_light1_slider);
            light1Pwm.setIcon("mdi:led-on"); 
            light1Pwm.setUnitOfMeasurement("%");

            light2Pwm.setName("Light 2 PWM");
            light2Pwm.onCommand(on_light2_slider);
            light2Pwm.setIcon("mdi:led-on"); 
            light2Pwm.setUnitOfMeasurement("%");


            Serial.println("MQTT Begin 1");
    }
}




void sendHaStatus(bool connected) {
  String msg = "0,0x03,0x06," + String(connected ? "1" : "0") + ",#";
  forwardToSTM32(msg.c_str(), msg.length());
  Serial.println("📶 Ha status: " + String(connected ? "conectado" : "desconectado"));
}


void mqtt_update(){
    if (ha_enabled){
            // Serial.println("=========================================");
            // Serial.println("=========================================");
            // Serial.println("=========================================");
            // Serial.println("mqtt_update");
            // Serial.println(temp_int);
            // Serial.println("=========================================");
            // Serial.println("=========================================");
            // Serial.println("=========================================");

            co2Ext.setValue(co2_ext);
            co2Int.setValue(co2_int);
            tempExt.setValue(temp_ext);
            tempInt.setValue(temp_int);

            humExt.setValue(hum_ext);
            humInt.setValue(hum_int);
            soilHum1.setValue(soil_1_hum);
            soilHum2.setValue(soil_2_hum);
            soilHum3.setValue(soil_3_hum);
            
            hum1LevelH.setState(level_hum_h);
            hum1LevelL.setState(level_hum_l);
            irrig1LevelL.setState(level_irrig_l);
            irrig1LevelLL.setState(level_irrig_ll);
            btConnected.setState(bt_connected);
            haConnected.setState(ha_connected);
            wifiConnect.setState(wifi_connected);


            switchFan1.setState(fan1_inf_on);
            switchFan2.setState(fan2_inf_on);
            switchFan3.setState(fan3_inf_on);
            switchLight1.setState(light1_on);
            switchLight2.setState(light2_on);
            switchIrrig1.setState(pump1_irr_on);
            switchIrrig2.setState(pump2_irr_on);
            switchHum1.setState(hum_1_on);
            switchHum2.setState(hum_2_on);
            switchDeHum1.setState(dehum_1_on);
            switchDeHum2.setState(dehum_2_on);
            switchRelay1.setState(relay_1_on);
            
            switchRelay2.setState(relay_2_on);
            switchRelay3.setState(relay_3_on);
            switchRelay4.setState(relay_4_on);
            switchRelay5.setState(relay_5_on);
            switchRelay6.setState(relay_6_on);

            fan1Pwm.setState(fan1_inf_pwm);
            fan2Pwm.setState(fan2_inf_pwm);
            fan3Pwm.setState(fan3_inf_pwm);
            light1Pwm.setState(light_pwm);
            light2Pwm.setState(light_pwm);

            // Serial.print("fan 2: ");
            // Serial.println(fan1Pwm.getCurrentState().toInt32());
            // Serial.println(fan1_inf_pwm);
            // Serial.println(fan2Pwm.getCurrentState().toInt32());
            // Serial.println(fan2_inf_pwm);
            // Serial.println("=========================================");

    }
}

void printValues(){

}

void on_fan1(bool state, HASwitch* sender){
    fan1_inf_on = (state ? HIGH : LOW);
    sender->setState(state);
    String msg = "0,0x04,0x00," + String(state ? "1" : "0") + ",#";
    if (bt_connected) forwardToSTM32(msg.c_str(), msg.length());
    
    Serial.println("fan 1");
}

void on_fan2(bool state, HASwitch* sender){
    fan2_inf_on = (state ? HIGH : LOW);
    sender->setState(state);
    String msg = "0,0x04,0x01," + String(state ? "1" : "0") + ",#";
    forwardToSTM32(msg.c_str(), msg.length());
    
    Serial.println("fan 2");
}

void on_fan3(bool state, HASwitch* sender){
    fan3_inf_on = (state ? HIGH : LOW);
    sender->setState(state);
    String msg = "0,0x04,0x02," + String(state ? "1" : "0") + ",#";
    forwardToSTM32(msg.c_str(), msg.length());
    
    Serial.println("fan 3");
}

void on_light1(bool state, HASwitch* sender){
    light1_on = (state ? HIGH : LOW);
    sender->setState(state);
    String msg = "0,0x04,0x03," + String(state ? "1" : "0") + ",#";
    forwardToSTM32(msg.c_str(), msg.length());
    
    Serial.println("light 1");
}

void on_light2(bool state, HASwitch* sender){
    light2_on = (state ? HIGH : LOW);
    sender->setState(state);
    String msg = "0,0x04,0x03," + String(state ? "1" : "0") + ",#";
    forwardToSTM32(msg.c_str(), msg.length());
    
    Serial.println("light 2");
}

void on_pump_irr(bool state, HASwitch* sender){
    pump1_irr_on = (state ? HIGH : LOW);
    sender->setState(state);
    String msg = "0,0x04,0x06," + String(state ? "1" : "0") + ",#";
    forwardToSTM32(msg.c_str(), msg.length());
    Serial.println("pump");
}

void on_hum_1(bool state, HASwitch* sender){
    hum_1_on = (state ? HIGH : LOW);
    sender->setState(state);
    String msg = "0,0x04,0x05," + String(state ? "1" : "0") + ",#";
    forwardToSTM32(msg.c_str(), msg.length());
    Serial.println("hum 1");
    
}

void on_hum_2(bool state, HASwitch* sender){
    hum_2_on = (state ? HIGH : LOW);
    sender->setState(state);
    String msg = "0,0x04,0x05," + String(state ? "1" : "0") + ",#";
    forwardToSTM32(msg.c_str(), msg.length());
    Serial.println("hum 2");
    
}

void on_dehum_1(bool state, HASwitch* sender){
    dehum_1_on = (state ? HIGH : LOW);
    sender->setState(state);
    String msg = "0,0x04,0x04," + String(state ? "1" : "0") + ",#";
    forwardToSTM32(msg.c_str(), msg.length());
    Serial.println("dehum 1");
    
}

void on_dehum_2(bool state, HASwitch* sender){
    dehum_2_on = (state ? HIGH : LOW);
    sender->setState(state);
    String msg = "0,0x04,0x04," + String(state ? "1" : "0") + ",#";
    forwardToSTM32(msg.c_str(), msg.length());
    Serial.println("dehum 2");
    
}

void on_irrig_1(bool state, HASwitch* sender){
    pump1_irr_on = (state ? HIGH : LOW);
    sender->setState(state);
    String msg = "0,0x04,0x06," + String(state ? "1" : "0") + ",#";
    forwardToSTM32(msg.c_str(), msg.length());
    Serial.println("irrig_1");
    
}

void on_irrig_2(bool state, HASwitch* sender){
    pump2_irr_on = (state ? HIGH : LOW);
    sender->setState(state);
    String msg = "0,0x04,0x06," + String(state ? "1" : "0") + ",#";
    forwardToSTM32(msg.c_str(), msg.length());
    Serial.println("irrig_2");
    
}


void on_relay1(bool state, HASwitch* sender){
    relay_1_on = (state ? HIGH : LOW);
    sender->setState(state);
    
    String msg = "0,0x04,0x09," + String(state ? "1" : "0") + ",#";
    forwardToSTM32(msg.c_str(), msg.length());
    Serial.println("relay 1: ");
    
}

void on_relay2(bool state, HASwitch* sender){
    relay_2_on = (state ? HIGH : LOW);
    sender->setState(state);
    
    String msg = "0,0x04,0x0A," + String(state ? "1" : "0") + ",#";
    forwardToSTM32(msg.c_str(), msg.length());
    Serial.println("relay 2");
    
}

void on_relay3(bool state, HASwitch* sender){
    relay_3_on = (state ? HIGH : LOW);
    sender->setState(state);
    String msg = "0,0x04,0x0B," + String(state ? "1" : "0") + ",#";
    forwardToSTM32(msg.c_str(), msg.length());
    Serial.println("relay 3");
    
}

void on_relay4(bool state, HASwitch* sender){
    relay_4_on = (state ? HIGH : LOW);
    sender->setState(state);
    String msg = "0,0x04,0x0C," + String(state ? "1" : "0") + ",#";
    forwardToSTM32(msg.c_str(), msg.length());
    Serial.println("relay 4");
    
}

void on_relay5(bool state, HASwitch* sender){
    relay_5_on = (state ? HIGH : LOW);
    sender->setState(state);
    String msg = "0,0x04,0x0D," + String(state ? "1" : "0") + ",#";
    forwardToSTM32(msg.c_str(), msg.length());
    Serial.println("relay 5");
    
}

void on_relay6(bool state, HASwitch* sender){
    relay_6_on = (state ? HIGH : LOW);
    sender->setState(state);
    String msg = "0,0x04,0x0E," + String(state ? "1" : "0") + ",#";
    forwardToSTM32(msg.c_str(), msg.length());
    Serial.println("relay 6");
    
}

void on_fan1_slider(HANumeric number, HANumber* sender){
    fan1_inf_pwm = number.toFloat();
    String msg = "0,0x05,0x00," + String(fan1_inf_pwm)+ + ",#";
    forwardToSTM32(msg.c_str(), msg.length());
    sender->setState(number);   
    Serial.println("fan1 pwm");   
}

void on_fan2_slider(HANumeric number, HANumber* sender){
    fan2_inf_pwm = number.toFloat();
    String msg = "0,0x05,0x01," + String(fan2_inf_pwm)+ + ",#";
    forwardToSTM32(msg.c_str(), msg.length());
    sender->setState(number);   
    Serial.println("fan2 pwm");   
}

void on_fan3_slider(HANumeric number, HANumber* sender){
    fan3_inf_pwm = number.toFloat();
    String msg = "0,0x05,0x02," + String(fan3_inf_pwm)+ + ",#";
    forwardToSTM32(msg.c_str(), msg.length());
    sender->setState(number);   
    Serial.println("fan3 pwm");   
}

void on_light1_slider(HANumeric number, HANumber* sender){
    light_pwm = number.toFloat();
    String msg = "0,0x05,0x03," + String(light_pwm)+ + ",#";
    forwardToSTM32(msg.c_str(), msg.length());
    sender->setState(number);   
    Serial.println("light1 pwm");   
}

void on_light2_slider(HANumeric number, HANumber* sender){
    light_pwm = number.toFloat();
    String msg = "0,0x05,0x03," + String(light_pwm)+ + ",#";
    forwardToSTM32(msg.c_str(), msg.length());
    sender->setState(number);   
    Serial.println("light2 pwm");   
}