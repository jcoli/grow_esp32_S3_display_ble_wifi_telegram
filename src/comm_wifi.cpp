/** Version: 0c
Tecnocoli - 02/2026
jcoli - Jeferson Coli - jcoli@tecnocoli.com.br
ESP32 - Grown
**/
#include "comm_wifi.h"
#include "greenhouse_instance.h"
#include "uart_protocol.h"

void initWiFi() {
    String ssid = gh.getValueS7(0); // ssid_name
    String pwd  = gh.getValueS7(1); // ssid_pwd

    Serial.println(" Init WIFI");
    if (ssid.length() == 0) {
        Serial.println("❌ SSID não configurado pelo STM32!");
        return;
    }
    Serial.println(" Init WIFI 1");
    if (wifi_enabled) {
        WiFi.begin(ssid.c_str(), pwd.c_str());
        delay(200);
        int tent = 0;
        while ((WiFi.status() != WL_CONNECTED) && (tent < 5) && (wifi_enabled)) {
            delay(500);
            tent++;
            Serial.print(".");
        }
        if (WiFi.status() == WL_CONNECTED) {
            Serial.println("\n✅ Wi-Fi conectado");
            wifi_connected = true;
            sendWiFiStatus(wifi_connected);
            if (!tzConfigured) {
                setenv("TZ", "UTC3", 1);
                tzset();
                tzConfigured = true;
            }
            timeClient.begin();
            timeClient.setTimeOffset(0);
            wifiInitialized = true;
            sendTimeToSTM32();
            delay(3000);
            initTelegramBot();
        } else {
            Serial.println("\n❌ Wi-Fi falhou");
            wifi_connected = false;
            sendWiFiStatus(wifi_connected);
        }
        delay(500);
    }
}

String getFormattedDateTime() {
    if (!wifi_connected) return "1970-01-01 00:00:00";
    timeClient.update();
    time_t epochTime = timeClient.getEpochTime();
    struct tm *ptm = gmtime(&epochTime);
    char buffer[20];
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", ptm);
    return String(buffer);
}

void sendTimeToSTM32() {
    if (!wifi_connected) return;
    timeClient.update();
    time_t now = timeClient.getEpochTime();
    struct tm *tm_info = localtime(&now);

    char time_str[16];
    char date_str[16];
    snprintf(time_str, sizeof(time_str), "%02d:%02d", tm_info->tm_hour, tm_info->tm_min);
    snprintf(date_str, sizeof(date_str), "%02d/%02d", tm_info->tm_mday, tm_info->tm_mon + 1);

    gh.setValueS7(0, time_str); // time para a tela
    gh.setValueS7(1, date_str); // date para a tela

    char datetime_payload[64];
    snprintf(datetime_payload, sizeof(datetime_payload), "%d,%d,%d,%d,%d,%d,%d",
             tm_info->tm_year + 1900, tm_info->tm_mon + 1, tm_info->tm_mday,
             tm_info->tm_hour, tm_info->tm_min, tm_info->tm_sec, tm_info->tm_wday + 1);

    uart_send_value(GH_LOCAL_ID, 9, 9, datetime_payload);
    Serial.printf("⏰ Hora enviada ao STM32: %s\n", datetime_payload);
}

void sendWiFiStatus(bool connected) {
    char buf[8]; snprintf(buf, sizeof(buf), "%d", connected ? 1 : 0);
    uart_send_value(GH_LOCAL_ID, 1, 4, buf); // wifi_connected? Ajustar PID S1
}

// =========================================================================
// Loop de manutencao do WiFi — chamado no loop() do main.cpp.
// Reconecta se cair, atualiza NTP e envia hora/data ao STM32 periodicamente.
// =========================================================================
void handleWiFiLoop() {
    static unsigned long loopDelay_wifi = 0;
    const unsigned long TIMER_WIFI = 30000;  // ajuste conforme defines.h

    if (millis() - loopDelay_wifi < TIMER_WIFI) return;
    loopDelay_wifi = millis();

    if (!wifi_enabled) return;

    if (WiFi.status() == WL_CONNECTED) {
        if (!wifi_connected) {
            wifi_connected = true;
            sendWiFiStatus(true);
        }
        timeClient.update();
        sendTimeToSTM32();
    } else {
        if (wifi_connected) {
            wifi_connected = false;
            sendWiFiStatus(false);
        }
        WiFi.reconnect();
    }
}