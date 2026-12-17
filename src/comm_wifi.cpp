/**
Version: 0c
Tecnocoli - 02/2026
jcoli - Jeferson Coli - jcoli@tecnocoli.com.br
ESP32 - Grown
**/
// comm_wifi.cpp
#include "comm_wifi.h"


void initWiFi() {
  String ssid = gh.getString(7, 0, ""); // PID 0 = SSID
  String pwd  = gh.getString(7, 1, ""); // PID 1 = Password

  Serial.println("📶 Init WIFI");
    
  if (ssid.length() == 0) {
      Serial.println("❌ SSID não configurado pelo STM32!");
      return;
  }

  Serial.println("📶 Init WIFI 1");
  
  if (wifi_enabled){
    WiFi.begin(ssid.c_str(), pwd.c_str());
    delay(200);

    int tent = 0;
    while ((WiFi.status() != WL_CONNECTED) && (tent<5) && (wifi_enabled)) {
      delay(500);
      tent++;
      Serial.print(".");
    }

    if (WiFi.status() == WL_CONNECTED){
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
          
          // CORRIGIDO: Envia datetime usando a nova função
          sendTimeToSTM32(); 
          
          delay(3000);
          initTelegramBot();
        }else{
          Serial.println("\n❌ Wi-Fi falhou");
          wifi_connected = false;
          sendWiFiStatus(wifi_connected);
    }
    delay(500);
  }
}



String getFormattedDateTime() {
  if (!wifi_connected) return "1970-01-01 00:00:00";

  timeClient.update(); // atualiza o tempo interno
  time_t epochTime = timeClient.getEpochTime();

  struct tm *ptm = gmtime(&epochTime);
  // OU, se quiser horário local:
  // struct tm *ptm = localtime(&epochTime);

  char buffer[20];
  strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", ptm);
  return String(buffer);
}

void sendTimeToSTM32() {
    if (!wifi_connected) return;

    timeClient.update();
    time_t now = timeClient.getEpochTime();
    struct tm *tm_info = localtime(&now);

    // 1. Atualiza o gh local (Single Source of Truth) para o Display
    char time_str[16];
    char date_str[16];
    snprintf(time_str, sizeof(time_str), "%02d:%02d", tm_info->tm_hour, tm_info->tm_min);
    snprintf(date_str, sizeof(date_str), "%02d/%02d", tm_info->tm_mday, tm_info->tm_mon + 1);
    
    gh.setString(7, 0, time_str); // PID 0 = Hora para a tela
    gh.setString(7, 1, date_str); // PID 1 = Data para a tela

    // 2. Monta a string de data/hora para o STM32 (Ano,Mes,Dia,Hora,Min,Seg,DiaSem)
    char datetime_payload[64];
    snprintf(datetime_payload, sizeof(datetime_payload), 
             "%d,%d,%d,%d,%d,%d,%d",
             tm_info->tm_year + 1900,
             tm_info->tm_mon + 1,
             tm_info->tm_mday,
             tm_info->tm_hour,
             tm_info->tm_min,
             tm_info->tm_sec,
             tm_info->tm_wday + 1);

    // 3. Envia para o STM32 usando a função dedicada
    uart_send_datetime(datetime_payload);
    
    Serial.printf("⏰ Hora enviada ao STM32: %s\n", datetime_payload); 
}


void handleWiFiLoop() {
  wl_status_t status = WiFi.status();

  if (status == WL_CONNECTED && wifi_enabled) { // Corrigido: WL_CONNECTED em vez de WiFi.status()
    if (!wifi_connected ) {
      wifi_connected = true;
      sendWiFiStatus(true);
      
      if (!tzConfigured) {
        setenv("TZ", "UTC3", 1); 
        tzset();
        tzConfigured = true;
      }

      if (!wifiInitialized) {
        timeClient.begin();
        timeClient.setTimeOffset(0); 
        wifiInitialized = true;
        sendTimeToSTM32(); // CORRIGIDO
      } 
    }
  } else {
    if (status == WL_DISCONNECTED && wifi_enabled) {
      if (wifi_connected) {
        wifi_connected = false;
        sendWiFiStatus(false);
      }
      WiFi.reconnect();
    }
  }  
  if (wifi_connected && (millis() - lastNtpSync > NTP_SYNC_INTERVAL)) {
    sendTimeToSTM32();
    lastNtpSync = millis();
  }
}

// CORRIGIDO: Retorna apenas os números, sem o 9,9,9 e sem o #
String buildDateTimeMessage() {
  if (!wifi_connected) {
    return "0,0,0,0,0,0,0";
  }

  timeClient.update();
  time_t now = timeClient.getEpochTime();
  struct tm *tm_info = localtime(&now);

  char buffer[64];
  snprintf(buffer, sizeof(buffer), "%d,%d,%d,%d,%d,%d,%d",
           tm_info->tm_year + 1900,
           tm_info->tm_mon + 1,
           tm_info->tm_mday,
           tm_info->tm_hour,
           tm_info->tm_min,
           tm_info->tm_sec,
           tm_info->tm_wday + 1);
  return String(buffer);
}




void sendWiFiStatus(bool connected) {
  // CORRIGIDO: Usando o novo protocolo (Service 1, PID 4 = WiFi)
  uart_send_int(1, 4, connected ? 1 : 0);
  Serial.println("📶 Wi-Fi status: " + String(connected ? "conectado" : "desconectado"));
}