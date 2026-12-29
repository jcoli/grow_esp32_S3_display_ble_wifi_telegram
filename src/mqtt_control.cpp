/**
Version: 0e
Tecnocoli - 02/2026
jcoli - Jeferson Coli - jcoli@tecnocoli.com.br
ESP32 - Grown - Single Source of Truth Integration

Refactor SSOT:
- Atuadores -> Service 4 (STM32 canonical). S3 (legado) removido.
- Sensores -> Service 2 (getSensorValue).
- Levels -> Service 3 (getStatusValue).
- PWM -> Service 5 (getValueS5 / setValueS5).
- Rede -> Service 7 (getValueS7 / setValueS7).
- Envio UART -> uart_send_value(from, service, pid, value).
- Removidos: light2_on, light2_pwm, fert1LevelL, fert1LevelLL (sem equivalente no STM32).
- uniqueId dos HASensorNumber passou a usar macStr (multi-device no HA).
**/

#include "mqtt_control.h"
#include "greenhouse_instance.h"
#include "uart_protocol.h"

extern byte mac[6];
extern IPAddress broker_ip;

static String s_ha_host;
static String s_ha_user;
static String s_ha_pwd;
static String s_ha_devname;

static void mqtt_load_creds() {
    s_ha_host    = gh.getValueS7(5);   // ha_ip
    s_ha_user    = gh.getValueS7(6);   // ha_user
    s_ha_pwd     = gh.getValueS7(7);   // ha_pwd
    s_ha_devname = gh.getValueS7(8);   // ha_device_name
}

WiFiClient wifiClient1;
HADevice device;
HAMqtt mqtt(wifiClient1, device, 50);

String macStr = "humHevel1H" + String(mac[5], HEX) + String(mac[4], HEX) + String(mac[3], HEX) + String(mac[2], HEX) + String(mac[1], HEX) + String(mac[0], HEX);

// Topicos HA
String hum_level_h     = "humHevel1H" + macStr;
String hum_level_l     = "humHevel1L" + macStr;
String irrig_level_l   = "irrigHevel1L" + macStr;
String irrig_level_ll  = "irrigHevel1LL" + macStr;
String bt_connect      = "btConnected" + macStr;
String wifi_connect    = "wiFiConnect" + macStr;
String ha_connect      = "haConnected" + macStr;

String switchfan1      = "switchFan1" + macStr;
String switchfan2      = "switchFan2" + macStr;
String switchfan3      = "switchFan3" + macStr;
String switchlight1    = "switchLight1" + macStr;
String switchirrig1    = "switchIrrig1" + macStr;
String switchirrig2    = "switchIrrig2" + macStr;
String switchhum1      = "switchHum1" + macStr;
String switchhum2      = "switchHum2" + macStr;
String switchdehum1    = "switchDeHum1" + macStr;
String switchdehum2    = "switchDeHum2" + macStr;
String switchrelay1    = "switchRelay1" + macStr;
String switchrelay2    = "switchRelay2" + macStr;
String switchrelay3    = "switchRelay3" + macStr;
String switchrelay4    = "switchRelay4" + macStr;
String switchrelay5    = "switchRelay5" + macStr;
String switchrelay6    = "switchRelay6" + macStr;
String fan1pwm         = "fan1Pwm" + macStr;
String fan2pwm         = "fan2Pwm" + macStr;
String fan3pwm         = "fan3Pwm" + macStr;
String light1pwm       = "light1Pwm" + macStr;
String co2ext          = "CO2Ext" + macStr;
String co2int          = "CO2Int" + macStr;
String tempext         = "tempExt" + macStr;
String tempint         = "tempInt" + macStr;
String humext          = "humExt" + macStr;
String humint          = "humInt" + macStr;
String soilhum1        = "soilHum1" + macStr;
String soilhum2        = "soilHum2" + macStr;
String soilhum3        = "soilHum3" + macStr;

// =========================================================================
// ENTIDADES HA
// =========================================================================

// Binarios (levels + conectividade) — HABinarySensor
HABinarySensor hum1LevelH(hum_level_h.c_str());
HABinarySensor hum1LevelL(hum_level_l.c_str());
HABinarySensor irrig1LevelL(irrig_level_l.c_str());
HABinarySensor irrig1LevelLL(irrig_level_ll.c_str());
HABinarySensor btConnected(bt_connect.c_str());
HABinarySensor wifiConnect(wifi_connect.c_str());
HABinarySensor haConnected(ha_connect.c_str());

// Atuadores — HASwitch (sem switchLight2 — sem equivalente no STM32)
HASwitch switchFan1(switchfan1.c_str());
HASwitch switchFan2(switchfan2.c_str());
HASwitch switchFan3(switchfan3.c_str());
HASwitch switchLight1(switchlight1.c_str());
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

// PWM — HANumber (sem light2Pwm — sem equivalente no STM32)
HANumber fan1Pwm(fan1pwm.c_str());
HANumber fan2Pwm(fan2pwm.c_str());
HANumber fan3Pwm(fan3pwm.c_str());
HANumber light1Pwm(light1pwm.c_str());

// Sensores numericos — HASensorNumber (uniqueId com macStr)
HASensorNumber co2Ext(co2ext.c_str(),     HASensorNumber::PrecisionP1);
HASensorNumber co2Int(co2int.c_str(),     HASensorNumber::PrecisionP1);
HASensorNumber tempExt(tempext.c_str(),   HASensorNumber::PrecisionP1);
HASensorNumber tempInt(tempint.c_str(),   HASensorNumber::PrecisionP1);
HASensorNumber humExt(humext.c_str(),     HASensorNumber::PrecisionP1);
HASensorNumber humInt(humint.c_str(),     HASensorNumber::PrecisionP1);
HASensorNumber soilHum1(soilhum1.c_str(), HASensorNumber::PrecisionP1);
HASensorNumber soilHum2(soilhum2.c_str(), HASensorNumber::PrecisionP1);
HASensorNumber soilHum3(soilhum3.c_str(), HASensorNumber::PrecisionP1);

// =========================================================================
// CALLBACKS DOS ATUADORES (HA -> STM32)
// PID S4 canonico do STM32 (ver S4_ALIASES).
// =========================================================================

void on_fan1(bool state, HASwitch* sender) {
    gh.setActuatorValue(0x00, state);
    sender->setState(state);
    uart_send_value(GH_LOCAL_ID, 4, 0x00, state ? "1" : "0");
    Serial.println("fan 1");
}

void on_fan2(bool state, HASwitch* sender) {
    gh.setActuatorValue(0x01, state);
    sender->setState(state);
    uart_send_value(GH_LOCAL_ID, 4, 0x01, state ? "1" : "0");
    Serial.println("fan 2");
}

void on_fan3(bool state, HASwitch* sender) {
    gh.setActuatorValue(0x02, state);
    sender->setState(state);
    uart_send_value(GH_LOCAL_ID, 4, 0x02, state ? "1" : "0");
    Serial.println("fan 3");
}

void on_light1(bool state, HASwitch* sender) {
    gh.setActuatorValue(0x03, state);
    sender->setState(state);
    uart_send_value(GH_LOCAL_ID, 4, 0x03, state ? "1" : "0");
    Serial.println("light 1");
}

void on_hum_1(bool state, HASwitch* sender) {
    gh.setActuatorValue(0x07, state);   // hum_1_on
    sender->setState(state);
    uart_send_value(GH_LOCAL_ID, 4, 0x07, state ? "1" : "0");
    Serial.println("hum 1");
}

void on_hum_2(bool state, HASwitch* sender) {
    gh.setActuatorValue(0x05, state);   // pump_hum_on
    sender->setState(state);
    uart_send_value(GH_LOCAL_ID, 4, 0x05, state ? "1" : "0");
    Serial.println("hum 2");
}

void on_dehum_1(bool state, HASwitch* sender) {
    gh.setActuatorValue(0x08, state);   // dehum_1_on
    sender->setState(state);
    uart_send_value(GH_LOCAL_ID, 4, 0x08, state ? "1" : "0");
    Serial.println("dehum 1");
}

void on_dehum_2(bool state, HASwitch* sender) {
    gh.setActuatorValue(0x04, state);   // pump_dehum_on
    sender->setState(state);
    uart_send_value(GH_LOCAL_ID, 4, 0x04, state ? "1" : "0");
    Serial.println("dehum 2");
}

void on_irrig_1(bool state, HASwitch* sender) {
    gh.setActuatorValue(0x06, state);   // pump_irr_on
    sender->setState(state);
    uart_send_value(GH_LOCAL_ID, 4, 0x06, state ? "1" : "0");
    Serial.println("irrig_1");
}

void on_irrig_2(bool state, HASwitch* sender) {
    gh.setActuatorValue(0x0F, state);   // irrig_status
    sender->setState(state);
    uart_send_value(GH_LOCAL_ID, 4, 0x0F, state ? "1" : "0");
    Serial.println("irrig_2");
}

void on_relay1(bool state, HASwitch* sender) {
    gh.setActuatorValue(0x09, state);
    sender->setState(state);
    uart_send_value(GH_LOCAL_ID, 4, 0x09, state ? "1" : "0");
    Serial.println("relay 1");
}

void on_relay2(bool state, HASwitch* sender) {
    gh.setActuatorValue(0x0A, state);
    sender->setState(state);
    uart_send_value(GH_LOCAL_ID, 4, 0x0A, state ? "1" : "0");
    Serial.println("relay 2");
}

void on_relay3(bool state, HASwitch* sender) {
    gh.setActuatorValue(0x0B, state);
    sender->setState(state);
    uart_send_value(GH_LOCAL_ID, 4, 0x0B, state ? "1" : "0");
    Serial.println("relay 3");
}

void on_relay4(bool state, HASwitch* sender) {
    gh.setActuatorValue(0x0C, state);
    sender->setState(state);
    uart_send_value(GH_LOCAL_ID, 4, 0x0C, state ? "1" : "0");
    Serial.println("relay 4");
}

void on_relay5(bool state, HASwitch* sender) {
    gh.setActuatorValue(0x0D, state);
    sender->setState(state);
    uart_send_value(GH_LOCAL_ID, 4, 0x0D, state ? "1" : "0");
    Serial.println("relay 5");
}

void on_relay6(bool state, HASwitch* sender) {
    gh.setActuatorValue(0x0E, state);
    sender->setState(state);
    uart_send_value(GH_LOCAL_ID, 4, 0x0E, state ? "1" : "0");
    Serial.println("relay 6");
}

// =========================================================================
// SLIDERS PWM (Service 5)
// =========================================================================

void on_fan1_slider(HANumeric number, HANumber* sender) {
    int v = (int)number.toFloat();
    gh.setValueS5(0, v);
    sender->setState(number);
    char buf[8]; snprintf(buf, sizeof(buf), "%d", v);
    uart_send_value(GH_LOCAL_ID, 5, 0, buf);
    Serial.println("fan1 pwm");
}

void on_fan2_slider(HANumeric number, HANumber* sender) {
    int v = (int)number.toFloat();
    gh.setValueS5(1, v);
    sender->setState(number);
    char buf[8]; snprintf(buf, sizeof(buf), "%d", v);
    uart_send_value(GH_LOCAL_ID, 5, 1, buf);
    Serial.println("fan2 pwm");
}

void on_fan3_slider(HANumeric number, HANumber* sender) {
    int v = (int)number.toFloat();
    gh.setValueS5(2, v);
    sender->setState(number);
    char buf[8]; snprintf(buf, sizeof(buf), "%d", v);
    uart_send_value(GH_LOCAL_ID, 5, 2, buf);
    Serial.println("fan3 pwm");
}

void on_light1_slider(HANumeric number, HANumber* sender) {
    int v = (int)number.toFloat();
    gh.setValueS5(3, v);
    sender->setState(number);
    char buf[8]; snprintf(buf, sizeof(buf), "%d", v);
    uart_send_value(GH_LOCAL_ID, 5, 3, buf);
    Serial.println("light1 pwm");
}

// =========================================================================
// ATUALIZACAO DO HA (gh -> HA)
// =========================================================================

void mqtt_update() {
    if (!ha_enabled) return;

    // Sensores (Service 2)
    tempInt.setValue(gh.getSensorValue(0));    // temp_int
    tempExt.setValue(gh.getSensorValue(1));    // temp_ext
    humInt.setValue(gh.getSensorValue(2));     // hum_int
    humExt.setValue(gh.getSensorValue(3));     // hum_ext
    co2Int.setValue(gh.getSensorValue(4));     // co2_int
    co2Ext.setValue(gh.getSensorValue(5));     // co2_ext
    soilHum1.setValue(gh.getSensorValue(8));   // soil_1_hum
    soilHum2.setValue(gh.getSensorValue(9));   // soil_2_hum
    soilHum3.setValue(gh.getSensorValue(10));  // soil_3_hum

    // Levels (Service 3)
    hum1LevelH.setState(gh.getStatusValue(0x03));    // level_hum_h
    hum1LevelL.setState(gh.getStatusValue(0x02));    // level_hum_l
    irrig1LevelL.setState(gh.getStatusValue(0x00));  // level_irrig_l
    irrig1LevelLL.setState(gh.getStatusValue(0x01)); // level_irrig_ll

    // Conectividade (estado proprio do ESP32)
    btConnected.setState(bt_connected);
    haConnected.setState(ha_connected);
    wifiConnect.setState(wifi_connected);

    // Atuadores (Service 4) — PID S4 canonico do STM32
    switchFan1.setState(gh.getActuatorValue(0x00));
    switchFan2.setState(gh.getActuatorValue(0x01));
    switchFan3.setState(gh.getActuatorValue(0x02));
    switchLight1.setState(gh.getActuatorValue(0x03));
    switchHum1.setState(gh.getActuatorValue(0x07));
    switchHum2.setState(gh.getActuatorValue(0x05));
    switchDeHum1.setState(gh.getActuatorValue(0x08));
    switchDeHum2.setState(gh.getActuatorValue(0x04));
    switchIrrig1.setState(gh.getActuatorValue(0x06));
    switchIrrig2.setState(gh.getActuatorValue(0x0F));
    switchRelay1.setState(gh.getActuatorValue(0x09));
    switchRelay2.setState(gh.getActuatorValue(0x0A));
    switchRelay3.setState(gh.getActuatorValue(0x0B));
    switchRelay4.setState(gh.getActuatorValue(0x0C));
    switchRelay5.setState(gh.getActuatorValue(0x0D));
    switchRelay6.setState(gh.getActuatorValue(0x0E));

    // PWM (Service 5)
    fan1Pwm.setState((float)gh.getValueS5(0));
    fan2Pwm.setState((float)gh.getValueS5(1));
    fan3Pwm.setState((float)gh.getValueS5(2));
    light1Pwm.setState((float)gh.getValueS5(3));
}

// =========================================================================
// INICIALIZACAO E LOOP
// =========================================================================

void mqtt_begin() {
    Serial.println("MQTT Begin");
    if (!ha_enabled) return;

    WiFi.macAddress(mac);
    device.setUniqueId(mac, 6);
    device.setName(ha_device_name.c_str());
    device.setSoftwareVersion(version);
    device.setManufacturer(manufacturer.c_str());
    device.setModel(model.c_str());
    device.enableSharedAvailability();

    // Sensores Binarios (levels + conectividade)
    hum1LevelH.setName("Nivel Hum H");      hum1LevelH.setIcon("mdi:water-alert");
    hum1LevelL.setName("Nivel Hum L");      hum1LevelL.setIcon("mdi:water-alert");
    irrig1LevelL.setName("Nivel Irrig L");  irrig1LevelL.setIcon("mdi:water-alert");
    irrig1LevelLL.setName("Nivel Irrig LL"); irrig1LevelLL.setIcon("mdi:water-alert");
    btConnected.setName("BlueTooth");       btConnected.setIcon("mdi:bluetooth");
    haConnected.setName("Home Assitant");   haConnected.setIcon("mdi:home-assistant");
    wifiConnect.setName("Wi-Fi");           wifiConnect.setIcon("mdi:wifi");

    // Sensores Numericos
    tempInt.setName("Temp Intern");  tempInt.setUnitOfMeasurement("°C");
    tempExt.setName("Temp Extern");  tempExt.setUnitOfMeasurement("°C");
    humInt.setName("Hum Intern");    humInt.setUnitOfMeasurement("%");
    humExt.setName("Hum Extern");    humExt.setUnitOfMeasurement("%");
    soilHum1.setName("Soil Hum 1");  soilHum1.setUnitOfMeasurement("%");
    soilHum2.setName("Soil Hum 2");  soilHum2.setUnitOfMeasurement("%");
    soilHum3.setName("Soil Hum 3");  soilHum3.setUnitOfMeasurement("%");
    co2Ext.setName("C02 Extern");    co2Ext.setUnitOfMeasurement("ppm");
    co2Int.setName("C02 Intern");    co2Int.setUnitOfMeasurement("ppm");

    // Switches (atuadores — Service 4 no STM32)
    switchFan1.setName("Fan 1");               switchFan1.onCommand(on_fan1);      switchFan1.setIcon("mdi:fan");
    switchFan2.setName("Fan 2");               switchFan2.onCommand(on_fan2);      switchFan2.setIcon("mdi:fan");
    switchFan3.setName("Fan 3");               switchFan3.onCommand(on_fan3);      switchFan3.setIcon("mdi:fan");
    switchLight1.setName("Light 1");           switchLight1.onCommand(on_light1);  switchLight1.setIcon("mdi:led-on");
    switchHum1.setName("Umidificador 1");      switchHum1.onCommand(on_hum_1);     switchHum1.setIcon("mdi:power-plug");
    switchHum2.setName("Umidificador 2");      switchHum2.onCommand(on_hum_2);     switchHum2.setIcon("mdi:power-plug");
    switchDeHum1.setName("Desumidificador 1"); switchDeHum1.onCommand(on_dehum_1); switchDeHum1.setIcon("mdi:power-plug");
    switchDeHum2.setName("Desumidificador 2"); switchDeHum2.onCommand(on_dehum_2); switchDeHum2.setIcon("mdi:power-plug");
    switchIrrig1.setName("Irrigação 1");       switchIrrig1.onCommand(on_irrig_1); switchIrrig1.setIcon("mdi:power-plug");
    switchIrrig2.setName("Irrigação 2");       switchIrrig2.onCommand(on_irrig_2); switchIrrig2.setIcon("mdi:power-plug");
    switchRelay1.setName("Rele 1");            switchRelay1.onCommand(on_relay1);  switchRelay1.setIcon("mdi:power-plug");
    switchRelay2.setName("Rele 2");            switchRelay2.onCommand(on_relay2);  switchRelay2.setIcon("mdi:power-plug");
    switchRelay3.setName("Rele 3");            switchRelay3.onCommand(on_relay3);  switchRelay3.setIcon("mdi:power-plug");
    switchRelay4.setName("Rele 4");            switchRelay4.onCommand(on_relay4);  switchRelay4.setIcon("mdi:power-plug");
    switchRelay5.setName("Rele 5");            switchRelay5.onCommand(on_relay5);  switchRelay5.setIcon("mdi:power-plug");
    switchRelay6.setName("Rele 6");            switchRelay6.onCommand(on_relay6);  switchRelay6.setIcon("mdi:power-plug");

    // Numbers (PWM — Service 5 no STM32)
    fan1Pwm.setName("Fan 1 PWM");     fan1Pwm.onCommand(on_fan1_slider);   fan1Pwm.setIcon("mdi:fan");     fan1Pwm.setUnitOfMeasurement("%");
    fan2Pwm.setName("Fan 2 PWM");     fan2Pwm.onCommand(on_fan2_slider);   fan2Pwm.setIcon("mdi:fan");     fan2Pwm.setUnitOfMeasurement("%");
    fan3Pwm.setName("Fan 3 PWM");     fan3Pwm.onCommand(on_fan3_slider);   fan3Pwm.setIcon("mdi:fan");     fan3Pwm.setUnitOfMeasurement("%");
    light1Pwm.setName("Light 1 PWM"); light1Pwm.onCommand(on_light1_slider); light1Pwm.setIcon("mdi:led-on"); light1Pwm.setUnitOfMeasurement("%");

    Serial.println("MQTT Begin 1");
}

void sendHaStatus(bool connected) {
    // ha_connected = Service 3, PID 0x06 (STM32 S3_ALIASES)
    char buf[8];
    snprintf(buf, sizeof(buf), "%d", connected ? 1 : 0);
    uart_send_value(GH_LOCAL_ID, 3, 0x06, buf);
    Serial.println("HA status: " + String(connected ? "conectado" : "desconectado"));
}

void mqtt_stop() {
    ha_enabled = false;
    if (ha_connected) {
        mqtt.disconnect();
    }
    ha_connected = false;
}

bool mqttInit() {
    delay(1000);
    ha_enabled = true;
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

void mqtt_loop() {
    if (ha_connected && ha_enabled) {
        mqtt.loop();
    } else {
        ha_connected = false;
        if (ha_enabled) {
            String broker_ip_str = gh.getValueS7(5);
            String user_str      = gh.getValueS7(6);
            String pwd_str       = gh.getValueS7(7);

            if (broker_ip_str.length() > 0 &&
                mqtt.begin(broker_ip_str.c_str(), user_str.c_str(), pwd_str.c_str())) {
                ha_connected = true;
                sendHaStatus(ha_connected);
                mqtt.loop();
            }
        }
    }
}

void handleMQTTLoop() {
    if (millis() - loopDelay_mqtt > TIMER_MQTT) {
        loopDelay_mqtt = millis();
        if (ha_connected) {
            mqtt_loop();
        }
    }

    if (millis() - loopDelay_send_mqtt > TIMER_SEND_MQTT) {
        loopDelay_send_mqtt = millis();

        if (ha_connected) {
            sendHaStatus(ha_connected);
            mqtt_update();
        } else {
            if (mqttInit()) {
                sendHaStatus(ha_connected);
            }
        }
    }
}