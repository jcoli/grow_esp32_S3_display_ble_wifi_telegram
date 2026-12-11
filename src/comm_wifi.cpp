/**
Version: 0c
Tecnocoli - 02/2026
jcoli - Jeferson Coli - jcoli@tecnocoli.com.br
ESP32 - Grown
**/
// comm_wifi.cpp
#include "comm_wifi.h"




void initWiFi() {
  Serial.print("Conectando ao Wi-Fi: ");
  // delay(1000);
  if (wifi_enabled){
    Serial.print(ssid_name);
    Serial.print(",");
    Serial.println(ssid_pwd);
    delay(200);
    WiFi.begin(ssid_name, ssid_pwd);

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
              setenv("TZ", "UTC3", 1); // Ex: UTC-3 = Brasília
              tzset();
              tzConfigured = true;
          }
          timeClient.begin();
          timeClient.setTimeOffset(0); // TZ já configurado
          wifiInitialized = true;
          String msg = buildDateTimeMessage();
          forwardToSTM32(msg.c_str(), msg.length());
          delay(3000);
          initTelegramBot();
        }else{
          Serial.println("\n✅ Wi-Fi falhou");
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
//   String dateTime = getFormattedDateTime();
  String msg = buildDateTimeMessage();
        
  
  Display::update();
  
  forwardToSTM32(msg.c_str(), msg.length());
  Serial.println("⏰ Hora enviada: " + msg); 
}

void handleWiFiLoop() {
  wl_status_t status = WiFi.status();

  if (status ==  WiFi.status() && wifi_enabled) {
    
    if (!wifi_connected ) {
      wifi_connected = false;
      sendWiFiStatus(false);
      initWiFi();
      Serial.println("📶 Wi-Fi status 1 " );  
      // Configura fuso horário na primeira conexão
      if (!tzConfigured) {
        setenv("TZ", "UTC3", 1); // Ex: UTC-3 = Brasília
        tzset();
        tzConfigured = true;
      }

      // Inicializa NTP na primeira conexão
      if (!wifiInitialized) {
        timeClient.begin();
        timeClient.setTimeOffset(0); // TZ já configurado
        wifiInitialized = true;
        String msg = buildDateTimeMessage();
        forwardToSTM32(msg.c_str(), msg.length());
      } 
      if (wifi_connected){
        // mqttInit();
         sendWiFiStatus(true);
    
      }
      
    }
  } else {
    
    
    // Tenta reconectar automaticamente
    if (status == WL_DISCONNECTED && wifi_enabled) {
      WiFi.reconnect();
    }
  }  
  if (wifi_connected && (millis() - lastNtpSync > NTP_SYNC_INTERVAL)) {
    sendTimeToSTM32();
    lastNtpSync = millis();
  }
}

String buildDateTimeMessage() {
  if (!wifi_connected) {
    return "9,9,3,0,0,0,0,0,0,#";
  }

  timeClient.update();
  time_t now = timeClient.getEpochTime();

  struct tm *tm_info = localtime(&now); // converte para fuso local
  struct tm *utc = gmtime(&now);
  struct tm *local = localtime(&now);

  Serial.printf("UTC:  %02d:%02d\n", utc->tm_hour, utc->tm_min);
  Serial.printf("Local: %02d:%02d\n", local->tm_hour, local->tm_min);

  String datetime = "";
  
        datetime = String(tm_info->tm_year + 1900) + "," + // ano
                    String(tm_info->tm_mon + 1) + "," +  // mês (0-11 → +1)
                    String(tm_info->tm_mday) + "," +     // dia (1-31)
                    String(tm_info->tm_hour) + "," +
                    String(tm_info->tm_min) + "," +
                    String(tm_info->tm_sec) + "," +
                    String(tm_info->tm_wday + 1); // domingo = 0 → +1 para 1-7
  

                        

  return "9,9,9," + datetime + ",#";
}



void sendWiFiStatus(bool connected) {
  static bool lastReported = !connected; // força envio inicial
  Serial.println("📶 Wi-Fi status: " );
  // if (connected != lastReported) {
    String msg = "0,0x03,0x04," + String(connected ? "1" : "0") + ",#";
    forwardToSTM32(msg.c_str(), msg.length());
    // Serial.println("📶 Wi-Fi status: " + String(connected ? "conectado" : "desconectado"));
    // lastReported = connected;
  // }
}