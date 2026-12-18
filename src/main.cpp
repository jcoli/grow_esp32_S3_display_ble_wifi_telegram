#include "main.h"

void setup() {
    Serial.begin(115200);
    delay(10000);
    
    // 1. Inicializa a "Verdade" (RAM-Only)
    gh.begin();
    
    // 2. Inicializa a UART com o STM32
    gh.setStorage(&storage_null);   // RAM-Only
    // NÃO chamar gh.loadAll() — não há o que carregar.

    uart_protocol_set_accept_peer_callback(esp32_accept_peer);
    uart_protocol_set_foreign_callback(nullptr);   // ou publicar MQTT
    uart_protocol_set_command_callback(esp32_command_dispatcher);   // UI só lê o gh
    uart_protocol_init();
    
    // 3. Registra o callback de controle (Service 6 e BLE)

    system_control_init();
    
    // 4. Inicializa Apenas o Display (Hardware)
    Display::begin();
    
    Serial.println("HMI ESP32-S3 Iniciado. Aguardando comandos do STM32...");
}

void loop() {
    // Comunicação não-bloqueante
    uart_protocol_poll();
    // uart_protocol_loop();
    handleWiFiLoop();
    handleMQTTLoop();
    handleBLELoop();
    handleTelegramLoop();
    
    // Atualiza as variáveis do EEZ com os dados do gh
    update_ui_variables();
    
    // O Display::update() cuida do lv_timer_handler e do eez::flow::tick
    Display::update();
    
    delay(5);
}