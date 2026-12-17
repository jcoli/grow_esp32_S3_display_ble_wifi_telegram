#include "comm_telegram.h"
#include "greenhouse_instance.h" // <--- Onde mora a verdade agora

// Ponteiros globais
WiFiClientSecure* secured_client = nullptr;
UniversalTelegramBot* bot = nullptr;

unsigned long bot_lasttime = 0;
bool bot_initialized = false;
unsigned long lastAlertTime = 0;

void initTelegramBot() {
    if (!wifi_connected) {
        Serial.println("[Telegram] ❌ Wi-Fi não conectado.");
        return;
    }
    time_t now = timeClient.getEpochTime();
   
    Serial.println("[Telegram] ❌ " + String(now));
    delay(2000);
    if (now < 1609459200) { // 2021-01-01
        Serial.println("[Telegram] ⚠️ NTP não sincronizado ainda. Aguardando...");
        return;
    }
    
    Serial.printf("[Telegram] Heap livre: %u bytes. Alocando bot...\n", ESP.getFreeHeap());
    
    secured_client = new WiFiClientSecure();
    secured_client->setCACert(TELEGRAM_CERTIFICATE_ROOT); 
    
    bot = new UniversalTelegramBot(BOT_TOKEN, *secured_client);
    bot->last_message_received = 0;

    bool sucess = bot->sendMessage(CHAT_ID, "Teste de conexao do Green Tomato bem sucedido!", "");
    
    if (sucess) {
        bot_initialized = true;
        Serial.println("[Telegram] ✅ SUCESSO! Bot inicializado e testado.");
    } else {
        bot_initialized = false;
        Serial.println("[Telegram] ❌ FALHA na API. Verifique o Token.");
    }
    // bot_initialized = true;
    Serial.println("[Telegram] Envie /start no celular para testar.");
}

void handleTelegramLoop() {
    if (!wifi_connected || !bot_initialized || bot == nullptr) {
        return;
    }else{
        // Serial.println("Telegram");
    }
    
    if (millis() - bot_lasttime > BOT_POLLING_INTERVAL) {
        bot_lasttime = millis();
        // Serial.println("Telegram 2");
        static int lastUpdateId = 0;
        
        HTTPClient http;
        String url = "https://api.telegram.org/bot" + String(BOT_TOKEN) + "/getUpdates?offset=" + String(lastUpdateId + 1) + "&timeout=1";
        
        http.begin(*secured_client, url);
        int httpCode = http.GET();
        
        if (httpCode == HTTP_CODE_OK) {
            String payload = http.getString();
            
            DynamicJsonDocument doc(4096);
            DeserializationError error = deserializeJson(doc, payload);
            
            if (!error) {
                bool ok = doc["ok"];
                if (ok) {
                    JsonArray result = doc["result"];
                    for (JsonObject update : result) {
                        int updateId = update["update_id"];
                        JsonObject message = update["message"];
                        
                        String chatId = String(message["chat"]["id"].as<int>());
                        String text = message["text"].as<String>();
                        
                        if (chatId == CHAT_ID) {
                            if (text == "/start") handleCommandStart(chatId);
                            else if (text == "/status") handleCommandStatus(chatId);
                            else if (text == "/ligar_irrigacao") handleCommandLigarIrrigacao(chatId);
                            else if (text == "/desligar_irrigacao") handleCommandDesligarIrrigacao(chatId);
                            else if (text == "/ajuda") handleCommandAjuda(chatId);
                            else bot->sendMessage(chatId, "❌ Comando não reconhecido. Use /ajuda.", "Markdown");
                        }
                        
                        if (updateId > lastUpdateId) {
                            lastUpdateId = updateId;
                        }
                    }
                }
            }
        }
        http.end();
    }
}

void handleCommandStart(const String& chat_id) {
    String msg = "🍅 *Green Tomato - Online!*\n\n";
    msg += "Bot inicializado com sucesso.\n";
    msg += "Use /status para ver os dados.";
    bot->sendMessage(chat_id, msg, "Markdown");
}

void handleCommandStatus(const String& chat_id) {
    // Lendo do gh (Single Source of Truth) em vez das variáveis antigas
    String msg = "📊 *Status Green Tomato*\n\n";
    msg += "🌡️ *Temperatura:*\n";
    msg += "Interna: " + String(gh.getFloat(2, 0, 0.0f), 1) + "°C\n";
    msg += "Externa: " + String(gh.getFloat(2, 1, 0.0f), 1) + "°C\n\n";
    msg += "💧 *Umidade:*\n";
    msg += "Ar (Int): " + String(gh.getFloat(2, 2, 0.0f), 1) + "%\n";
    msg += "Solo 1: " + String(gh.getFloat(2, 6, 0.0f), 1) + "%\n\n";
    msg += "📈 *VPD: " + String(gh.getFloat(2, 4, 0.0f), 2) + " kPa*\n\n";
    msg += "🕐 " + String(gh.getString(7, 0, "--:--")) + " - " + String(gh.getString(7, 1, "--/--"));
    
    bot->sendMessage(chat_id, msg, "Markdown");
}

void handleCommandLigarIrrigacao(const String& chat_id) {
    uart_send_int(3, 9, 1); // Service 3, PID 9 = Irrigação 1 (Ligar)
    bot->sendMessage(chat_id, "💧 *Irrigação ativada!*\nComando enviado ao controlador.");
}

void handleCommandDesligarIrrigacao(const String& chat_id) {
    uart_send_int(3, 9, 0); // Service 3, PID 9 = Irrigação 1 (Desligar)
    bot->sendMessage(chat_id, "⏹️ *Irrigação desativada!*\nComando enviado ao controlador.");
}

void handleCommandAjuda(const String& chat_id) {
    String msg = "🍅 *Comandos Disponíveis:*\n\n";
    msg += "/start - Iniciar bot\n";
    msg += "/status - Status completo da estufa\n";
    msg += "/ligar_irrigacao - Ligar bomba\n";
    msg += "/desligar_irrigacao - Desligar bomba\n";
    msg += "/ajuda - Mostrar esta ajuda";
    bot->sendMessage(chat_id, msg, "Markdown");
}

void checkAndSendAlerts() {
    if (millis() - lastAlertTime < ALERT_COOLDOWN) return;
    
    bool alertSent = false;
    String alertMsg = "🚨 *ALERTA Green Tomato*\n\n";
    
    float temp = gh.getFloat(2, 0, 0.0f);
    float soil1 = gh.getFloat(2, 6, 0.0f);
    
    if (temp > 35.0) {
        alertMsg += "🔥 *Temp Alta: " + String(temp, 1) + "°C*\n\n";
        alertSent = true;
    }
    if (soil1 > 0 && soil1 < 20.0) {
        alertMsg += "🏜️ *Solo 1 Seco: " + String(soil1, 1) + "%*\n\n";
        alertSent = true;
    }
    
    if (alertSent) {
        bot->sendMessage(CHAT_ID, alertMsg, "Markdown");
        lastAlertTime = millis();
        Serial.println("[Telegram] Alerta enviado!");
    }
}

void sendImmediateAlert(String message) {
    if (bot_initialized && wifi_connected && bot != nullptr) {
        bot->sendMessage(CHAT_ID, "🚨 *ALERTA IMEDIATO*\n\n" + message, "Markdown");
    }
}