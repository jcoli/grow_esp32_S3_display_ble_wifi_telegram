#ifndef __COMM_TELEGRAM_H__
#define __COMM_TELEGRAM_H__

#include <Arduino.h>
#include <WiFiClientSecure.h>
#include <UniversalTelegramBot.h>
#include <time.h>
#include "comm_wifi.h"
#include <HTTPClient.h>
#include <ArduinoJson.h>

#include "greenhouse_instance.h" 

#define BOT_TOKEN "9021216833:AAFwMZ0dnOHLuJ03zjiT5198SK2xlS2U_AQ"
const String CHAT_ID = "366444052";

#define BOT_POLLING_INTERVAL 60000
#define ALERT_COOLDOWN 60000

// Funções públicas
void initTelegramBot();
void handleTelegramLoop();
void handleTelegramCommands(int numMessages);
void handleCommandStart(const String& chat_id);
void handleCommandStatus(const String& chat_id);
void handleCommandLigarIrrigacao(const String& chat_id);
void handleCommandDesligarIrrigacao(const String& chat_id);
void handleCommandAjuda(const String& chat_id);
void checkAndSendAlerts();
void sendImmediateAlert(String message);

// Ponteiros globais (não alocam memória na inicialização)
extern WiFiClientSecure* secured_client;
extern UniversalTelegramBot* bot;
extern bool bot_initialized;

#endif