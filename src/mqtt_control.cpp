/**
Version: 0d
Tecnocoli - 02/2026
jcoli - Jeferson Coli - jcoli@tecnocoli.com.br
ESP32 - Grown - Single Source of Truth Integration
**/

#include "mqtt_control.h"



extern byte mac[6];
extern IPAddress broker_ip;

static String s_ha_host;
static String s_ha_user;
static String s_ha_pwd;
static String s_ha_devname;

static void mqtt_load_creds() {
    s_ha_host    = gh.getString(7, 5, "");  // ha_ip
    s_ha_user    = gh.getString(7, 6, "");  // ha_user
    s_ha_pwd     = gh.getString(7, 7, "");  // ha_pwd
    s_ha_devname = gh.getString(7, 8, "");  // ha_device_name
}


WiFiClient wifiClient1;
HADevice device;
HAMqtt mqtt(wifiClient1, device, 50);

String macStr = "humHevel1H" + String(mac[5], HEX) + String(mac[4], HEX) + String(mac[3], HEX) + String(mac[2], HEX) + String(mac[1], HEX) + String(mac[0], HEX);

// Tópicos HA
String hum_level_h = "humHevel1H" + macStr;
String hum_level_l = "humHevel1L" + macStr;
String irrig_level_l = "irrigHevel1L" + macStr;
String irrig_level_ll = "irrigHevel1LL" + macStr;
String fert_level_l = "fertgHevel1L" + macStr;
String fert_level_ll = "fertgHevel1LL" + macStr;
String bt_connect = "btConnected" + macStr;
String wifi_connect = "wiFiConnect" + macStr;
String ha_connect = "haConnected" + macStr;

String switchfan1 = "switchFan1" + macStr;
String switchfan2 = "switchFan2" + macStr;
String switchfan3 = "switchFan3" + macStr;
String switchlight1 = "switchLight1" + macStr;
String switchlight2 = "switchLight2" + macStr;
String switchirrig1 = "switchIrrig1" + macStr;
String switchirrig2 = "switchIrrig2" + macStr;
String switchhum1 = "switchHum1" + macStr;
String switchhum2 = "switchHum2" + macStr;
String switchdehum1 = "switchDeHum1" + macStr;
String switchdehum2 = "switchDeHum2" + macStr;
String switchrelay1 = "switchRelay1" + macStr;
String switchrelay2 = "switchRelay2" + macStr;
String switchrelay3 = "switchRelay3" + macStr;
String switchrelay4 = "switchRelay4" + macStr;
String switchrelay5 = "switchRelay5" + macStr;
String switchrelay6 = "switchRelay6" + macStr;
String fan1pwm = "fan1Pwm" + macStr;
String fan2pwm = "fan2Pwm" + macStr;
String fan3pwm = "fan3Pwm" + macStr;
String light1pwm = "light1Pwm" + macStr;
String light2pwm = "light2Pwm" + macStr;
String co2ext = "CO2Ext" + macStr;
String co2int = "CO2Int" + macStr;
String tempext = "tempExt" + macStr;
String tempint = "tempInt" + macStr;
String humext = "humExt" + macStr;
String humint = "humInt" + macStr;
String soilhum1 = "soilHum1" + macStr;
String soilhum2 = "soilHum2" + macStr;
String soilhum3 = "soilHum3" + macStr;

// Instâncias das Entidades HA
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

// =========================================================================
// CALLBACKS DOS ATUADORES (HA -> STM32)
// Substituindo o antigo forwardToSTM32() pelo uart_send_xxx()
// =========================================================================

void on_fan1(bool state, HASwitch* sender){
    // Atualiza o Single Source of Truth local (Service 3, PID 0 = Fan 1)
    gh.setBool(3, 0, state);
    sender->setState(state);
    
    // Envia para o STM32 via nova UART
    uart_send_int(3, 0, state ? 1 : 0);
    Serial.println("fan 1");
}

void on_fan2(bool state, HASwitch* sender){
    gh.setBool(3, 1, state);
    sender->setState(state);
    uart_send_int(3, 1, state ? 1 : 0);
    Serial.println("fan 2");
}

void on_fan3(bool state, HASwitch* sender){
    gh.setBool(3, 2, state);
    sender->setState(state);
    uart_send_int(3, 2, state ? 1 : 0);
    Serial.println("fan 3");
}

void on_light1(bool state, HASwitch* sender){
    gh.setBool(3, 3, state);
    sender->setState(state);
    uart_send_int(3, 3, state ? 1 : 0);
    Serial.println("light 1");
}

void on_light2(bool state, HASwitch* sender){
    gh.setBool(3, 4, state);
    sender->setState(state);
    uart_send_int(3, 4, state ? 1 : 0);
    Serial.println("light 2");
}

void on_hum_1(bool state, HASwitch* sender){
    gh.setBool(3, 5, state);
    sender->setState(state);
    uart_send_int(3, 5, state ? 1 : 0);
    Serial.println("hum 1");
}

void on_hum_2(bool state, HASwitch* sender){
    gh.setBool(3, 6, state);
    sender->setState(state);
    uart_send_int(3, 6, state ? 1 : 0);
    Serial.println("hum 2");
}

void on_dehum_1(bool state, HASwitch* sender){
    gh.setBool(3, 7, state);
    sender->setState(state);
    uart_send_int(3, 7, state ? 1 : 0);
    Serial.println("dehum 1");
}

void on_dehum_2(bool state, HASwitch* sender){
    gh.setBool(3, 8, state);
    sender->setState(state);
    uart_send_int(3, 8, state ? 1 : 0);
    Serial.println("dehum 2");
}

void on_irrig_1(bool state, HASwitch* sender){
    gh.setBool(3, 9, state);
    sender->setState(state);
    uart_send_int(3, 9, state ? 1 : 0);
    Serial.println("irrig_1");
}

void on_irrig_2(bool state, HASwitch* sender){
    gh.setBool(3, 10, state);
    sender->setState(state);
    uart_send_int(3, 10, state ? 1 : 0);
    Serial.println("irrig_2");
}

void on_relay1(bool state, HASwitch* sender){
    gh.setBool(3, 11, state);
    sender->setState(state);
    uart_send_int(3, 11, state ? 1 : 0);
    Serial.println("relay 1");
}

void on_relay2(bool state, HASwitch* sender){
    gh.setBool(3, 12, state);
    sender->setState(state);
    uart_send_int(3, 12, state ? 1 : 0);
    Serial.println("relay 2");
}

void on_relay3(bool state, HASwitch* sender){
    gh.setBool(3, 13, state);
    sender->setState(state);
    uart_send_int(3, 13, state ? 1 : 0);
    Serial.println("relay 3");
}

void on_relay4(bool state, HASwitch* sender){
    gh.setBool(3, 14, state);
    sender->setState(state);
    uart_send_int(3, 14, state ? 1 : 0);
    Serial.println("relay 4");
}

void on_relay5(bool state, HASwitch* sender){
    gh.setBool(3, 15, state);
    sender->setState(state);
    uart_send_int(3, 15, state ? 1 : 0);
    Serial.println("relay 5");
}

void on_relay6(bool state, HASwitch* sender){
    gh.setBool(3, 16, state);
    sender->setState(state);
    uart_send_int(3, 16, state ? 1 : 0);
    Serial.println("relay 6");
}

// --- Sliders PWM (Service 5) ---
void on_fan1_slider(HANumeric number, HANumber* sender){
    gh.setFloat(5, 0, number.toFloat());
    sender->setState(number);   
    uart_send_float(5, 0, number.toFloat());
    Serial.println("fan1 pwm");   
}

void on_fan2_slider(HANumeric number, HANumber* sender){
    gh.setFloat(5, 1, number.toFloat());
    sender->setState(number);   
    uart_send_float(5, 1, number.toFloat());
    Serial.println("fan2 pwm");   
}

void on_fan3_slider(HANumeric number, HANumber* sender){
    gh.setFloat(5, 2, number.toFloat());
    sender->setState(number);   
    uart_send_float(5, 2, number.toFloat());
    Serial.println("fan3 pwm");   
}

void on_light1_slider(HANumeric number, HANumber* sender){
    gh.setFloat(5, 3, number.toFloat());
    sender->setState(number);   
    uart_send_float(5, 3, number.toFloat());
    Serial.println("light1 pwm");   
}

void on_light2_slider(HANumeric number, HANumber* sender){
    gh.setFloat(5, 4, number.toFloat());
    sender->setState(number);   
    uart_send_float(5, 4, number.toFloat());
    Serial.println("light2 pwm");   
}

// =========================================================================
// ATUALIZAÇÃO DO HA (STM32 -> gh -> HA)
// =========================================================================
void mqtt_update(){
    if (ha_enabled){
        // Leitura dos Sensores (Service 2)
        tempInt.setValue(gh.getFloat(2, 0, 0.0f));
        tempExt.setValue(gh.getFloat(2, 1, 0.0f));
        humInt.setValue(gh.getFloat(2, 2, 0.0f));
        humExt.setValue(gh.getFloat(2, 3, 0.0f));
        co2Int.setValue(gh.getFloat(2, 4, 0.0f));
        co2Ext.setValue(gh.getFloat(2, 5, 0.0f));
        soilHum1.setValue(gh.getFloat(2, 6, 0.0f));
        soilHum2.setValue(gh.getFloat(2, 7, 0.0f));
        soilHum3.setValue(gh.getFloat(2, 8, 0.0f));
        
        // Leitura dos Binários (Service 1)
        hum1LevelH.setState(gh.getBool(1, 0, false));
        hum1LevelL.setState(gh.getBool(1, 1, false));
        irrig1LevelL.setState(gh.getBool(1, 2, false));
        irrig1LevelLL.setState(gh.getBool(1, 3, false));
        fert1LevelL.setState(gh.getBool(1, 4, false));
        fert1LevelLL.setState(gh.getBool(1, 5, false));
        
        btConnected.setState(bt_connected);
        haConnected.setState(ha_connected);
        wifiConnect.setState(wifi_connected);

        // Leitura dos Atuadores (Service 3)
        switchFan1.setState(gh.getBool(3, 0, false));
        switchFan2.setState(gh.getBool(3, 1, false));
        switchFan3.setState(gh.getBool(3, 2, false));
        switchLight1.setState(gh.getBool(3, 3, false));
        switchLight2.setState(gh.getBool(3, 4, false));
        switchHum1.setState(gh.getBool(3, 5, false));
        switchHum2.setState(gh.getBool(3, 6, false));
        switchDeHum1.setState(gh.getBool(3, 7, false));
        switchDeHum2.setState(gh.getBool(3, 8, false));
        switchIrrig1.setState(gh.getBool(3, 9, false));
        switchIrrig2.setState(gh.getBool(3, 10, false));
        switchRelay1.setState(gh.getBool(3, 11, false));
        switchRelay2.setState(gh.getBool(3, 12, false));
        switchRelay3.setState(gh.getBool(3, 13, false));
        switchRelay4.setState(gh.getBool(3, 14, false));
        switchRelay5.setState(gh.getBool(3, 15, false));
        switchRelay6.setState(gh.getBool(3, 16, false));

        // Leitura dos PWMs (Service 5)
        fan1Pwm.setState(gh.getFloat(5, 0, 0.0f));
        fan2Pwm.setState(gh.getFloat(5, 1, 0.0f));
        fan3Pwm.setState(gh.getFloat(5, 2, 0.0f));
        light1Pwm.setState(gh.getFloat(5, 3, 0.0f));
        light2Pwm.setState(gh.getFloat(5, 4, 0.0f));
    }
}

// =========================================================================
// INICIALIZAÇÃO E LOOP
// =========================================================================
void mqtt_begin(){
    Serial.println("MQTT Begin");
    if (ha_enabled){
        WiFi.macAddress(mac);
        device.setUniqueId(mac, 6);
        device.setName(ha_device_name.c_str());
        device.setSoftwareVersion(version);
        device.setManufacturer(manufacturer.c_str());
        device.setModel(model.c_str());
        device.enableSharedAvailability();

        // Sensores Binários
        hum1LevelH.setName("Nivel Hum H"); hum1LevelH.setIcon("mdi:water-alert");
        hum1LevelL.setName("Nivel Hum L"); hum1LevelL.setIcon("mdi:water-alert");
        irrig1LevelL.setName("Nivel Irrig L"); irrig1LevelL.setIcon("mdi:water-alert");
        irrig1LevelLL.setName("Nivel Irrig LL"); irrig1LevelLL.setIcon("mdi:water-alert");
        fert1LevelL.setName("Nivel Fert L"); fert1LevelL.setIcon("mdi:water-alert");
        fert1LevelLL.setName("Nivel Fert LL"); fert1LevelLL.setIcon("mdi:water-alert");
        btConnected.setName("BlueTooth"); btConnected.setIcon("mdi:bluetooth");
        haConnected.setName("Home Assitant"); haConnected.setIcon("mdi:home-assistant");
        wifiConnect.setName("Wi-Fi"); wifiConnect.setIcon("mdi:wifi");

        // Sensores Numéricos
        tempInt.setName("Temp Intern"); tempInt.setUnitOfMeasurement("°C");
        tempExt.setName("Temp Extern"); tempExt.setUnitOfMeasurement("°C");
        humInt.setName("Hum Intern"); humInt.setUnitOfMeasurement("%");
        humExt.setName("Hum Extern"); humExt.setUnitOfMeasurement("%");
        soilHum1.setName("Soil Hum 1"); soilHum1.setUnitOfMeasurement("%");
        soilHum2.setName("Soil Hum 2"); soilHum2.setUnitOfMeasurement("%");
        soilHum3.setName("Soil Hum 3"); soilHum3.setUnitOfMeasurement("%");
        co2Ext.setName("C02 Extern"); co2Ext.setUnitOfMeasurement("ppm");
        co2Int.setName("C02 Intern"); co2Int.setUnitOfMeasurement("ppm");

        // Switches
        switchFan1.setName("Fan 1"); switchFan1.onCommand(on_fan1); switchFan1.setIcon("mdi:fan"); 
        switchFan2.setName("Fan 2"); switchFan2.onCommand(on_fan2); switchFan2.setIcon("mdi:fan"); 
        switchFan3.setName("Fan 3"); switchFan3.onCommand(on_fan3); switchFan3.setIcon("mdi:fan"); 
        switchLight1.setName("Light 1"); switchLight1.onCommand(on_light1); switchLight1.setIcon("mdi:led-on"); 
        switchLight2.setName("Light 2"); switchLight2.onCommand(on_light2); switchLight2.setIcon("mdi:led-on"); 
        switchHum1.setName("Umidificador 1"); switchHum1.onCommand(on_hum_1); switchHum1.setIcon("mdi:power-plug");
        switchHum2.setName("Umidificador 2"); switchHum2.onCommand(on_hum_2); switchHum2.setIcon("mdi:power-plug");
        switchDeHum1.setName("Desumidificador 1"); switchDeHum1.onCommand(on_dehum_1); switchDeHum1.setIcon("mdi:power-plug");
        switchDeHum2.setName("Desumidificador 2"); switchDeHum2.onCommand(on_dehum_2); switchDeHum2.setIcon("mdi:power-plug");
        switchIrrig1.setName("Irrigação 1"); switchIrrig1.onCommand(on_irrig_1); switchIrrig1.setIcon("mdi:power-plug");
        switchIrrig2.setName("Irrigação 2"); switchIrrig2.onCommand(on_irrig_2); switchIrrig2.setIcon("mdi:power-plug");
        switchRelay1.setName("Rele 1"); switchRelay1.onCommand(on_relay1); switchRelay1.setIcon("mdi:power-plug");
        switchRelay2.setName("Rele 2"); switchRelay2.onCommand(on_relay2); switchRelay2.setIcon("mdi:power-plug");
        switchRelay3.setName("Rele 3"); switchRelay3.onCommand(on_relay3); switchRelay3.setIcon("mdi:power-plug");
        switchRelay4.setName("Rele 4"); switchRelay4.onCommand(on_relay4); switchRelay4.setIcon("mdi:power-plug");
        switchRelay5.setName("Rele 5"); switchRelay5.onCommand(on_relay5); switchRelay5.setIcon("mdi:power-plug");
        switchRelay6.setName("Rele 6"); switchRelay6.onCommand(on_relay6); switchRelay6.setIcon("mdi:power-plug");

        // Numbers (PWM)
        fan1Pwm.setName("Fan 1 PWM"); fan1Pwm.onCommand(on_fan1_slider); fan1Pwm.setIcon("mdi:fan"); fan1Pwm.setUnitOfMeasurement("%");
        fan2Pwm.setName("Fan 2 PWM"); fan2Pwm.onCommand(on_fan2_slider); fan2Pwm.setIcon("mdi:fan"); fan2Pwm.setUnitOfMeasurement("%");
        fan3Pwm.setName("Fan 3 PWM"); fan3Pwm.onCommand(on_fan3_slider); fan3Pwm.setIcon("mdi:fan"); fan3Pwm.setUnitOfMeasurement("%");
        light1Pwm.setName("Light 1 PWM"); light1Pwm.onCommand(on_light1_slider); light1Pwm.setIcon("mdi:led-on"); light1Pwm.setUnitOfMeasurement("%");
        light2Pwm.setName("Light 2 PWM"); light2Pwm.onCommand(on_light2_slider); light2Pwm.setIcon("mdi:led-on"); light2Pwm.setUnitOfMeasurement("%");

        Serial.println("MQTT Begin 1");
    }
}

void sendHaStatus(bool connected) {
    // Envia o status do HA para o STM32 usando o novo protocolo (Service 1, PID 7)
    uart_send_int(1, 7, connected ? 1 : 0);
    Serial.println("📶 Ha status: " + String(connected ? "conectado" : "desconectado"));
}

void mqtt_stop() {
    ha_enabled = false;
    if (ha_connected) {
        mqtt.disconnect();     // fecha TCP com o broker
    }
    ha_connected = false;
}

bool mqttInit() {
    delay(1000);
    if (!ha_enabled) return false;
    if (!wifi_connected) {
        Serial.println("Wifi not connect - broker");
        return false;
    }

    mqtt_load_creds();

    if (s_ha_host.length() == 0) {
        Serial.println("HA IP not configured by STM32 yet.");
        return false;
    }

    if (mqtt.begin(s_ha_host.c_str(), s_ha_user.c_str(), s_ha_pwd.c_str())) {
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
}

void mqtt_loop(){
    if (ha_connected && ha_enabled){
        mqtt.loop();
    } else {
        ha_connected = false;
        if (ha_enabled){
            // Lê as credenciais do gh novamente
            String broker_ip_str = gh.getString(7, 5, "");
            String user_str      = gh.getString(7, 6, "");
            String pwd_str       = gh.getString(7, 7, "");

            if (broker_ip_str.length() > 0 && mqtt.begin(broker_ip_str.c_str(), user_str.c_str(), pwd_str.c_str())) {
                ha_connected = true;
                sendHaStatus(ha_connected);
                mqtt.loop();
            }
        }
    }
}

void handleMQTTLoop(){
    if (millis() - loopDelay_mqtt > TIMER_MQTT){
        loopDelay_mqtt = millis();
        if (ha_connected){
            mqtt_loop();
        }
    }  

    if (millis() - loopDelay_send_mqtt > TIMER_SEND_MQTT){
        loopDelay_send_mqtt = millis();
        
        if (ha_connected){ 
            sendHaStatus(ha_connected);
            mqtt_update();
        } else {
            if (mqttInit()){
                sendHaStatus(ha_connected);
            }
        }
    }  
}