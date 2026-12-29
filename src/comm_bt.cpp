/**
Version: 0c
Tecnocoli - 02/2026
jcoli - Jeferson Coli - jcoli@tecnocoli.com.br
ESP32 - Grown
**/

#include "comm_bt.h"

NimBLECharacteristic* pTxBleChar = nullptr;
static bool bleConnected = false;
static unsigned long lastBleActivity = 0;
const unsigned long BLE_TIMEOUT = 600000; //

// Callback para escrita de característica
class BLEWriteCallback : public NimBLECharacteristicCallbacks {
    void onWrite(NimBLECharacteristic* pCharacteristic, NimBLEConnInfo& connInfo) override {
        std::string value = pCharacteristic->getValue();
        if (value.length() > 0) {
            lastBleActivity = millis(); // Atualiza o tempo da última atividade
            
            // Processa seus dados aqui
            String msg = String(value.c_str());
            char buf[64];
            snprintf(buf, sizeof(buf), "%s", value.c_str());
            uart_send_value(GH_LOCAL_ID, 9, 1, buf);
            // forwardToSTM32(value.c_str(), value.length()); // Removido: agora usamos uart_send_raw
            // on_ser_comm(msg); 
            // Serial.println("RX BLE: " + msg);
        }
    }
};

// Callbacks do Servidor BLE
class BLEServerCallback : public NimBLEServerCallbacks {
    void onConnect(NimBLEServer* pServer, NimBLEConnInfo& connInfo) override {
        Serial.println("[BLE] Cliente conectado");
        bt_connected = true;
        // Para de anunciar quando conecta (economia de energia e evita múltiplas conexões)
        NimBLEDevice::getAdvertising()->stop(); 
        lastBleActivity = millis(); // Zera o timer
    }

    void onDisconnect(NimBLEServer* pServer, NimBLEConnInfo& connInfo, int reason) override {
        Serial.println("[BLE] Cliente desconectado (Callback Oficial)");
        bt_connected = false;
        
        // CRUCIAL: Reinicia o advertising para aparecer nas buscas novamente
        NimBLEDevice::getAdvertising()->start();
        Serial.println("[BLE] Advertising reiniciado. Aguardando conexão...");
    }
    
    // Opcional: Tratar falhas de MTU ou atualizações
    void onMTUChange(uint16_t MTU, NimBLEConnInfo& connInfo) override {
        Serial.printf("[BLE] MTU atualizado: %d\n", MTU);
    }
};


void onDisconnect(NimBLEServer* pServer) {
    bleConnected = false;
    bt_connected = false;
    Serial.println("📴 Cliente BLE desconectado");
    // String msg = "0,0x03,0x05,0,#";
    // forwardToSTM32(msg.c_str(), msg.length()); // Removido
}


void initBLE() { 
    bt_enabled = true;
  if (bt_enabled){
    Serial.println("Init BLE");
    
    Serial.println(bt_name);
    if (bt_name.length() < 5){
      bt_name = "GreenTomato";
    }
    delay(1000);
    NimBLEDevice::init(bt_name.c_str());
    NimBLEServer* server = NimBLEDevice::createServer();
    server->setCallbacks(new BLEServerCallback()); 
    NimBLEService* service = server->createService(SERVICE_UUID);
    auto pRxChar = service->createCharacteristic(RX_CHAR_UUID, NIMBLE_PROPERTY::WRITE);
    pRxChar->setCallbacks(new BLEWriteCallback());

    pTxBleChar = service->createCharacteristic(TX_CHAR_UUID, NIMBLE_PROPERTY::NOTIFY);

    // Serial.println("Init BLE 1");

    // service->start();
    NimBLEAdvertising* pAdvertising = NimBLEDevice::getAdvertising();
    pAdvertising->start();
   
  }
}

bool isBLEConnected() {
  return bleConnected;
}

void handleBLELoop() {
    // Se estiver conectado, verifica se o app "sumiu"
    if (bt_connected) {
        unsigned long now = millis();
        if (now - lastBleActivity > BLE_TIMEOUT) {
            Serial.println("[BLE] TIMEOUT DETECTADO! App parece desconectado. Forçando reset...");
            
            // 1. Atualiza estado
            bt_connected = false;
            
            // 2. Desconecta o cliente atual (se houver)
            NimBLEServer* pServer = NimBLEDevice::getServer();
            if (pServer) {
                // Pega o ID da conexão atual e desconecta
                // Nota: Em setups simples, geralmente só temos 1 conexão (index 0)
                pServer->disconnect(0); 
            }
            
            // 3. Garante que o advertising volte
            NimBLEDevice::getAdvertising()->start();
            
            Serial.println("[BLE] Sistema recuperado. Aguardando reconexão...");
            lastBleActivity = millis(); // Reseta o timer
        }
    }
}

void bleActivity(){
    lastBleActivity = millis();
}

// =========================================================================
// ENVIO DE MENSAGENS PARA O BLE (Substitui o antigo forwardToBLE do comm_serial)
// =========================================================================
void forwardToBLE(const String& msg) {
    if (pTxBleChar) {
        pTxBleChar->setValue(msg.c_str());
        pTxBleChar->notify();
    }
}

void forwardToBLE(const char* msg) {
    if (pTxBleChar && msg) {
        pTxBleChar->setValue(msg);
        pTxBleChar->notify();
    }
}



void ble_send_raw_notification(const char* msg) {
    if (bt_connected) {
        pTxBleChar->setValue(msg);
        pTxBleChar->notify();
    } else {
        Serial.println("⚠️ BLE desconectado. PONG descartado.");
    }
}

