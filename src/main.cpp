/**
 * Version: 1.0 (Adaptado para ESP32-S3 + LovyanGFX + EEZ-Studio)
 * Tecnocoli - Jeferson Coli - jcoli@tecnocoli.com.br
 */

#include "main.h"

// Instância global dos dados da estufa
GreenhouseData current_data;

// Timers não-bloqueantes
// unsigned long loopDelay_update = 0;
// const unsigned long TIMER_UPDATE = 2000; // Atualiza sensores a cada 2 segundos

void setup() {
    // 1. Serial primeiro (USB CDC ou UART)
    Serial.begin(115200);
    Display::begin();
    delay(2000); // Delay curto e seguro no S3
    
    Serial.println("\n==================================================");
    Serial.println("   🍅 GREEN TOMATO S3 - INICIANDO SISTEMA");
    Serial.println("==================================================");

    // 2. LED de Status (USAR GPIO 16, NÃO USE O GPIO 2 NO S3)
    // pinMode(16, OUTPUT);
    // digitalWrite(16, HIGH);

    // 3. Inicializa Display, LVGL e EEZ-UI (Já configurado com PSRAM)
    

    // 4. Inicialização dos Módulos de Comunicação
    // DICA: Descomente UM por vez para testar e isolar problemas
    
    Serial.println("[SYS] Iniciando comunicação Serial com STM32...");
    initSerial();
    
    // Serial.println("[SYS] Iniciando Wi-Fi...");
    // initWiFi();
    
    // Serial.println("[SYS] Iniciando BLE...");
    // initBLE();
    
    // Serial.println("[SYS] Iniciando MQTT...");
    // mqtt_begin();
    Display::update();
    Serial.println("✅ Gateway modular iniciado com sucesso!");
    Serial.println("==================================================\n");
}

void loop() {
    // ---------------------------------------------------------
    // 1. LOOPS DE COMUNICAÇÃO (Devem rodar rápido, sem delay)
    // ---------------------------------------------------------
    handleSerialLoop();
    handleWiFiLoop();
    handleBLELoop();
    
    if (wifi_connected) {
      handleMQTTLoop();
    }

    

    // ---------------------------------------------------------
    // 3. ATUALIZAÇÃO DE ESTADO (Sensores e Lógica)
    //    Pode ser mais lento (ex: a cada 2 segundos)
    // ---------------------------------------------------------
    if (millis() - loopDelay_update > TIMER_UPDATE) { 
        loopDelay_update = millis();
        updateSystemState();
        Display::update();
        Serial.println("✅ Display Update");
    }
    
    loopTelegram();
    delay(50); 
}

// ============================================================
// ATUALIZAÇÃO DO ESTADO GLOBAL (PRODUTOR DE DADOS)
// ============================================================
void updateSystemState() {
    // 1. Mapeia variáveis globais do sistema para a struct current_data
    current_data.temp_int_eez = temp_int;       // Certifique-se que 'temp_int' existe em variables.h
    current_data.temp_ext_eez = temp_ext;
    current_data.hum_int_eez  = hum_int;
    current_data.hum_ext_eez  = hum_ext;
    current_data.vpd_eez      = vpd_int; 

    current_data.fan1_pwm_eez = fan1_inf_pwm;
    current_data.fan2_pwm_eez = fan2_inf_pwm;
    current_data.fan3_pwm_eez = fan3_inf_pwm;
    current_data.light_pwm_eez = light_pwm;

    current_data.fan1_on_eez   = fan1_inf_on;
    current_data.fan2_on_eez   = fan2_inf_on;
    current_data.fan3_on_eez   = fan3_inf_on;
    current_data.light_on_eez  = light1_on;
    
    current_data.relay1_on_eez = relay_1_on;
    current_data.relay2_on_eez = relay_2_on;
    current_data.relay3_on_eez = relay_3_on;
    current_data.relay4_on_eez = relay_4_on;
    // current_data.relay5_on_eez = relay_5_on; // Descomente se existir
    // current_data.relay6_on_eez = relay_6_on;

    current_data.hum1_on_eez   = hum_1_on;
    current_data.pump1_on_eez  = pump1_irr_on;
    current_data.pump2_on_eez  = pump_hum_on;

    current_data.level_irrig_l_eez  = level_irrig_l;
    current_data.level_irrig_ll_eez = level_irrig_ll;
    current_data.level_hum_ll_eez   = level_hum_l;

    current_data.light_hr_on_eez    = light_hr_on_stp;
    current_data.light_min_on_eez   = light_min_on_stp;
    current_data.light_hr_off_eez   = light_hr_off_stp;
    current_data.light_min_off_eez  = light_min_off_stp;

    current_data.irr_1_hr_stp_eez   = irr_1_hr_stp;
    current_data.irr_1_min_stp_eez  = irr_1_min_stp;
    current_data.irr_2_hr_stp_eez   = irr_2_hr_stp;
    current_data.irr_2_min_stp_eez  = irr_2_min_stp;

    // 2. ENVIAR DADOS PARA A UI DO EEZ-STUDIO
    // (Chama as funções que estão no seu eez_vars.cpp)
    char buf[32];
    
    snprintf(buf, sizeof(buf), "%.1f", current_data.temp_int_eez);
    set_var_temp_int(buf);
    
    snprintf(buf, sizeof(buf), "%.1f", current_data.temp_ext_eez);
    set_var_temp_ext(buf);
    
    snprintf(buf, sizeof(buf), "%.1f%%", current_data.hum_int_eez);
    set_var_hum_int(buf);
    
    snprintf(buf, sizeof(buf), "%.1f%%", current_data.hum_ext_eez);
    set_var_hum_ext(buf);

    snprintf(buf, sizeof(buf), "%.2f", current_data.vpd_eez);
    set_var_vpd(buf);

    // Exemplo de Booleanos
    set_var_fan1_inf_on(current_data.fan1_on_eez);
    set_var_relay_1_on(current_data.relay1_on_eez);
    set_var_level_irrig_l(current_data.level_irrig_l_eez);
    
    // (Adicione os demais set_var_... conforme necessário)

    // Debug opcional no Serial
    // Serial.println("[SYS] Estado do sistema atualizado e enviado para UI.");
}