#include "comm_telegram.h"

// Ponteiros globais (alocação tardia para economizar RAM)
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
   
    Serial.println("[Telegram] ❌ " + now);
    delay(2000);
    if (now < 1609459200) { // 2021-01-01 (ajuste conforme necessário)
        Serial.println("[Telegram] ⚠️ NTP não sincronizado ainda. Aguardando...");
        // Não inicializa o bot sem hora correta
        return;
    }
    
    Serial.printf("[Telegram] Heap livre: %u bytes. Alocando bot...\n", ESP.getFreeHeap());
    
    // Alocação tardia
    secured_client = new WiFiClientSecure();
    secured_client->setCACert(TELEGRAM_CERTIFICATE_ROOT); 
    
    bot = new UniversalTelegramBot(BOT_TOKEN, *secured_client);

    bot->last_message_received = 0;
    
    

    // bool sucesso = bot->sendMessage(CHAT_ID, "🍅 *Teste de Conexão com Certificado SSL!*", "Markdown");
        // Teste de conexão simplificado (sem emojis ou Markdown para evitar bugs de encoding)
    bool sucesso = bot->sendMessage(CHAT_ID, "Teste de conexao do Green Tomato bem sucedido!", "");
    
    if (sucesso) {
        bot_initialized = true;
        Serial.println("[Telegram] ✅ SUCESSO! Bot inicializado e testado.");
    } else {
        bot_initialized = false;
        Serial.println("[Telegram] ❌ FALHA na API. Verifique: 1) Token correto? 2) Clicou em INICIAR no bot novo?");
    }
    bot_initialized = true;
    
    Serial.println("[Telegram] Envie /start no celular para testar.");
}

 

#include <HTTPClient.h>
#include <ArduinoJson.h>

void loopTelegram() {
    if (!wifi_connected || !bot_initialized || bot == nullptr) {
        return;
    }
    
    if (millis() - bot_lasttime > BOT_POLLING_INTERVAL) {
        bot_lasttime = millis();
        
        static int lastUpdateId = 0; // Mantém o último update_id processado
        
        Serial.print("[Telegram] Buscando updates a partir de: ");
        Serial.println(lastUpdateId + 1);
        
        // Faz a requisição HTTP diretamente
        HTTPClient http;
        String url = "https://api.telegram.org/bot" + String(BOT_TOKEN) + "/getUpdates?offset=" + String(lastUpdateId + 1) + "&timeout=1";
        
        // Serial.println("[Telegram] URL: " + url);
        
        http.begin(*secured_client, url);
        int httpCode = http.GET();
        
        Serial.print("[Telegram] HTTP Code: ");
        Serial.println(httpCode);
        
        if (httpCode == HTTP_CODE_OK) {
            String payload = http.getString();
            Serial.println("[Telegram] Payload recebido (" + String(payload.length()) + " bytes)");
            
            // Parseia o JSON manualmente
            DynamicJsonDocument doc(4096);
            DeserializationError error = deserializeJson(doc, payload);
            
            if (!error) {
                bool ok = doc["ok"];
                if (ok) {
                    JsonArray result = doc["result"];
                    int numUpdates = result.size();
                    
                    // Serial.print("[Telegram] Updates recebidos: ");
                    // Serial.println(numUpdates);
                    
                    for (JsonObject update : result) {
                        int updateId = update["update_id"];
                        JsonObject message = update["message"];
                        
                        String chatId = String(message["chat"]["id"].as<int>());
                        String text = message["text"].as<String>();
                        
                        // Serial.println("===========================================");
                        // Serial.print(" Update ID: ");
                        // Serial.println(updateId);
                        // Serial.print("📩 Chat ID: ");
                        // Serial.println(chatId);
                        // Serial.print("💬 Texto: ");
                        // Serial.println(text);
                        
                        if (chatId == CHAT_ID) {
                            Serial.println("✅ Processando comando...");
                            
                            if (text == "/start") {
                                handleCommandStart(chatId);
                            }
                            else if (text == "/status") {
                                handleCommandStatus(chatId);
                            }
                            else if (text == "/ligar_irrigacao") {
                                handleCommandLigarIrrigacao(chatId);
                            }
                            else if (text == "/desligar_irrigacao") {
                                handleCommandDesligarIrrigacao(chatId);
                            }
                            else if (text == "/ajuda") {
                                handleCommandAjuda(chatId);
                            }
                            else {
                                bot->sendMessage(chatId, "❌ Comando não reconhecido. Use /ajuda.", "Markdown");
                            }
                        }
                        
                        // Atualiza o último update_id processado
                        if (updateId > lastUpdateId) {
                            lastUpdateId = updateId;
                        }
                    }
                }
            } else {
                Serial.print("[Telegram] Erro ao parsear JSON: ");
                Serial.println(error.c_str());
            }
        } else {
            Serial.print("[Telegram] Erro HTTP: ");
            Serial.println(httpCode);
        }
        
        http.end();
    }
}

// ... (mantenha suas funções handleCommandStart, handleCommandStatus, etc. iguais) ...
void handleTelegramCommands(int numMessages) {
    for (int i = 0; i < numMessages; i++) {
        String chat_id = bot->messages[i].chat_id;
        String text = bot->messages[i].text;
        
        Serial.printf("[Telegram] Comando de %s: %s\n", chat_id.c_str(), text.c_str());
        
        if (text == "/start") {
            handleCommandStart(chat_id);
        }
        else if (text == "/status") {
            handleCommandStatus(chat_id);
        }
        // ... (resto dos comandos)
    }
}

void handleCommandStart(const String& chat_id) {
    String msg = "🍅 *Green Tomato - Online!*\n\n";
    msg += "Bot inicializado com sucesso.\n";
    msg += "Use /status para ver os dados.";
    bot->sendMessage(chat_id, msg, "Markdown");
}

// ... (mantenha o resto das funções handleCommand...)

void handleCommandStatus(const String& chat_id) {
    String msg = "📊 *Status Green Tomato*\n\n";
    msg += "🌡️ *Temperatura:*\n";
    msg += "Interna: " + String(temp_int, 1) + "°C\n";
    msg += "Externa: " + String(temp_ext, 1) + "°C\n\n";
    msg += "💧 *Umidade:*\n";
    msg += "Ar (Int): " + String(hum_int, 1) + "%\n";
    msg += "Solo 1: " + String(soil_1_hum, 1) + "%\n\n";
    msg += "📈 *VPD: " + String(vpd_int, 2) + " kPa*\n\n";
    msg += "🕐 " + dateTimeActual;
    
    bot->sendMessage(chat_id, msg, "Markdown");
}

void handleCommandLigarIrrigacao(const String& chat_id) {
    // Aqui você integrará com o STM32 depois. Por enquanto, só responde.
    bot->sendMessage(chat_id, "💧 *Irrigação ativada!*\nComando enviado ao controlador.");
    Serial.println("[Telegram] Irrigação ligada via comando");
}

void handleCommandDesligarIrrigacao(const String& chat_id) {
    bot->sendMessage(chat_id, "⏹️ *Irrigação desativada!*\nComando enviado ao controlador.");
    Serial.println("[Telegram] Irrigação desligada via comando");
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
    
    if (temp_int > 35.0) {
        alertMsg += "🔥 *Temp Alta: " + String(temp_int, 1) + "°C*\n\n";
        alertSent = true;
    }
    if (soil_1_hum > 0 && soil_1_hum < 20.0) {
        alertMsg += "🏜️ *Solo 1 Seco: " + String(soil_1_hum, 1) + "%*\n\n";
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