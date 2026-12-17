/**
 * @file greenhouse_aliases.h
 * @brief Tabelas de aliases (nome ↔ PID) para todos os serviços
 * 
 * ⚠️  ARQUIVO GERADO AUTOMATICAMENTE - NÃO EDITAR MANUALMENTE
 *     Para atualizar, execute: python scripts/generate_aliases.py
 * 
 * @author Jeferson Coli - jcoli@tecnocoli.com.br
 * @version 1.0
 * @date 2026-04-28
 * @source pid_schema.py (Python dict)
 */

#ifndef GREENHOUSE_ALIASES_H
#define GREENHOUSE_ALIASES_H
 
#include <Arduino.h>
#include <stdint.h>

// ============================================================================
// ESTRUTURA PARA MAPEAMENTO DE ALIASES 
// ============================================================================
struct PidAlias {
    const char* name;         // Nome simbólico: "temp_int_max_stp"
    uint8_t pid;              // PID numérico: 0x00
    const char* description;  // Descrição humana: "Temperatura Maxima Interna"
    const char* unit;         // Unidade: "°C", "%", "h", etc.
    const char* type;         // Tipo de dado: "int", "float", "bool", "str"
};
 
// ============================================================================
// SERVICE 1: LIMITS/SETTINGS (int + Flash) - 53 PIDs getValueS1ByName setValueS1ByName getValueS1 setValueS1
// ============================================================================
static const PidAlias S1_ALIASES[] PROGMEM = {
    {"temp_int_max_stp", 0x00, "Temperatura Maxima Interna", "°C", "int"},
    {"temp_int_min_stp", 0x01, "Temperatura Minima Interna", "°C", "int"},
    {"hum_int_max_stp",  0x02, "Umidade Maxima Interna", "%", "int"},
    {"hum_int_min_stp",  0x03, "Umidade Minima Interna", "%", "int"},
    {"soil_hum_max_stp", 0x04, "Umidade Maxima do Solo", "%", "int"},
    {"soil_hum_min_stp", 0x05, "Umidade Minima do Solo", "%", "int"},
    {"light_on_hr_stp",  0x06, "Iluminação ON (hora)", "h", "int"},
    {"light_on_min_stp", 0x07, "Iluminação ON (min)", "min", "int"},
    {"light_off_hr_stp", 0x08, "Iluminação OFF (hora)", "h", "int"},
    {"light_off_min_stp",0x09, "Iluminação OFF (min)", "min", "int"},
    {"pump_hr_irr_on_stp",  0x0A, "Rega ON (hora)", "h", "int"},
    {"pump_min_irr_on_stp", 0x0B, "Rega ON (min)", "min", "int"},
    {"pump_hr_irr_off_stp", 0x0C, "Rega OFF (hora)", "h", "int"},
    {"pump_min_irr_off_stp",0x0D, "Rega OFF (min)", "min", "int"}, 
    {"irr_interval_stp", 0x0E, "Rega Intervalo (h)", "h", "int"},
    {"irr_1_time_stp",     0x0F, "Rega Tempo (s)", "s", "int"}, 
    {"irr_1_hr_stp",     0x10, "Rega 1 (hora)", "h", "int"},
    {"irr_1_min_stp",    0x11, "Rega 1 (min)", "min", "int"},
    {"irr_2_hr_stp",     0x12, "Rega 2 (hora)", "h", "int"},
    {"irr_2_min_stp",    0x13, "Rega 2 (min)", "min", "int"},
    {"light_pwm_stp",    0x14, "Iluminação Intensidade (PWM)", "%", "int"},
    {"fan1_pwm_stp",     0x15, "Fan 1 Intensidade (PMW)", "%", "int"},
    {"fan2_pwm_stp",     0x16, "Fan 2 Intensidade (PMW)", "%", "int"},
    {"fan3_pwm_stp",     0x17, "Fan 3 Intensidade (PMW)", "%", "int"},
    {"fan1_pwm_light_stp", 0x18, "Fan 1 Intensidade Light (PMW)", "%", "int"},
    {"fan2_pwm_light_stp", 0x19, "Fan 2 Intensidade Light (PMW)", "%", "int"},
    {"fan3_pwm_light_stp", 0x1A, "Fan 3 Intensidade Light (PMW)", "%", "int"},
    {"irr_on_stp",       0x1B, "Rega ON", "", "int"},
    {"hum_int_on_stp",   0x1C, "Umidificador On", "", "int"},
    {"relay_1_on_hr_stp",  0x1D, "Relay1 ON (hora)", "h", "int"},
    {"relay_1_on_min_stp", 0x1E, "Relay1 ON (min)", "min", "int"},
    {"relay_1_off_hr_stp", 0x1F, "Relay1 OFF (hora)", "h", "int"},
    {"relay_1_off_min_stp",0x20, "Relay1 OFF (min)", "min", "int"},
    {"relay_2_on_hr_stp",  0x21, "Relay2 ON (hora)", "h", "int"},
    {"relay_2_on_min_stp", 0x22, "Relay2 ON (min)", "min", "int"},
    {"relay_2_off_hr_stp", 0x23, "Relay2 OFF (hora)", "h", "int"},
    {"relay_2_off_min_stp",0x24, "Relay2 OFF (min)", "min", "int"},
    {"relay_3_on_hr_stp",  0x25, "Relay3 ON (hora)", "h", "int"},
    {"relay_3_on_min_stp", 0x26, "Relay3 ON (min)", "min", "int"},
    {"relay_3_off_hr_stp", 0x27, "Relay3 OFF (hora)", "h", "int"},
    {"relay_3_off_min_stp",0x28, "Relay3 OFF (min)", "min", "int"},
    {"relay_4_on_hr_stp",  0x29, "Relay4 ON (hora)", "h", "int"},
    {"relay_4_on_min_stp", 0x2A, "Relay4 ON (min)", "min", "int"},
    {"relay_4_off_hr_stp", 0x2B, "Relay4 OFF (hora)", "h", "int"},
    {"relay_4_off_min_stp",0x2C, "Relay4 OFF (min)", "min", "int"},
    {"relay_1_red_stp", 0x2D, "Relay1 Redirect", "index", "int"},
    {"relay_2_red_stp", 0x2E, "Relay2 Redirect", "index", "int"},
    {"relay_3_red_stp", 0x2F, "Relay3 Redirect", "index", "int"},
    {"relay_4_red_stp", 0x30, "Relay4 Redirect", "index", "int"},
    {"vpd_int_max_stp", 0x31, "VPD Max", "kPa", "float"}, 
    {"vpd_int_min_stp", 0x32, "VPD Min", "kPa", "float"},
    {"co2_int_max",     0x33, "C02 Max", "ppm", "int"},
    {"co2_int_min",     0x34, "C02 Min", "ppm", "int"},
    {"buzzer_en",       0x35, "Buzzer Enabled", "en", "int"},
    {"lv_irr_en",       0x36, "Irrig Level Enabled", "en", "int"},    
    {"lv_hum_en",       0x37, "Hum Level Enabled", "en", "int"},
    {"irr_2_time_stp",  0x38, "Rega Tempo 2 (s)", "s", "int"}, 
    {"irr_3_time_stp",  0x39, "Rega Tempo 3 (s)", "s", "int"}, 
    {"irr_3_hr_stp",    0x3A, "Rega 3 (hora)", "h", "int"},
    {"irr_3_min_stp",   0x3B, "Rega 3 (min)", "min", "int"},
    {"irr_4_time_stp",  0x3C, "Rega Tempo 4(s)", "s", "int"},  
    {"irr_4_hr_stp",    0x3D, "Rega 4 (hora)", "h", "int"},
    {"irr_4_min_stp",   0x3E, "Rega 4 (min)", "min", "int"},
    {"irr_5_time_stp",  0x3F, "Rega Tempo 5 (s)", "s", "int"}, 
    {"irr_5_hr_stp",    0x40, "Rega 5 (hora)", "h", "int"},
    {"irr_5_min_stp",   0x41, "Rega 5 (min)", "min", "int"},
    {"irr_6_time_stp",  0x42, "Rega Tempo 6 (s)", "s", "int"}, 
    {"irr_6_hr_stp",    0x43, "Rega 6 (hora)", "h", "int"},
    {"irr_6_min_stp",   0x44, "Rega 6 (min)", "min", "int"},
    {"irr_7_time_stp",  0x45, "Rega Tempo 7 (s)", "s", "int"}, 
    {"irr_7_hr_stp",    0x46, "Rega 7 (hora)", "h", "int"},
    {"irr_7_min_stp",   0x47, "Rega 7 (min)", "min", "int"},
    {"irr_8_time_stp",  0x48, "Rega Tempo 8 (s)", "s", "int"}, 
    {"irr_8_hr_stp",    0x49, "Rega 8 (hora)", "h", "int"},
    {"irr_8_min_stp",   0x4A, "Rega 8 (min)", "min", "int"},
    {"irr_9_time_stp",  0x4B, "Rega Tempo 9 (s)", "s", "int"}, 
    {"irr_9_hr_stp",    0x4C, "Rega 9 (hora)", "h", "int"},
    {"irr_9_min_stp",   0x4D, "Rega 9 (min)", "min", "int"},
    {"irr_10_time_stp",  0x4E, "Rega Tempo 10 (s)", "s", "int"}, 
    {"irr_10_hr_stp",    0x4F, "Rega 10 (hora)", "h", "int"},
    {"irr_10_min_stp",   0x50, "Rega 10 (min)", "min", "int"}
    
    
};
#define S1_ALIAS_COUNT (sizeof(S1_ALIASES) / sizeof(S1_ALIASES[0]))

// ============================================================================
// SERVICE 2: SENSORS (float + RAM) - 12 PIDs getSensorValueByName setSensorValueByName getSensorValue setSensorValue
// ============================================================================
static const PidAlias S2_ALIASES[] PROGMEM = {
    {"temp_int",   0x00, "Temperatura interna", "°C", "float"},
    {"temp_ext",   0x01, "Temperatura externa", "°C", "float"},
    {"hum_int",    0x02, "Umidade interna", "%", "float"},
    {"hum_ext",    0x03, "Umidade externa", "%", "float"},
    {"co2_int",    0x04, "C02 interno", "ppm", "float"},
    {"co2_ext",    0x05, "C02 externo", "ppm", "float"},
    {"vpd_int",    0x06, "VPD Interno", "kPa", "float"},
    {"light_1_int",0x07, "Iluminação", "%", "float"},
    {"soil_1_hum", 0x08, "Umidade do Solo 1", "%", "float"}, 
    {"soil_2_hum", 0x09, "Umidade do Solo 2", "%", "float"},
    {"soil_3_hum", 0x0A, "Umidade do Solo 3", "%", "float"},
    {"soil_4_hum", 0x0B, "Umidade do Solo 4", "%", "float"}  
};
#define S2_ALIAS_COUNT (sizeof(S2_ALIASES) / sizeof(S2_ALIASES[0]))

// ============================================================================
// SERVICE 3: STATUS FLAGS (bool + RAM) - 7 PIDs getStatusValueByName setStatusValueByName getStatusValue setStatusValue
// ============================================================================
static const PidAlias S3_ALIASES[] PROGMEM = {
    {"level_irrig_l",  0x00, "Nivel da Agua Rega Low", "", "bool"},
    {"level_irrig_ll", 0x01, "Nivel da Agua Rega Low Low", "", "bool"},
    {"level_hum_l",    0x02, "Nivel da Água Desumificador Low", "", "bool"},
    {"level_hum_h",    0x03, "Nivel da Água Desumificador High", "", "bool"},
    {"wifi_connected", 0x04, "WiFi Connected", "", "bool"},
    {"bt_connected",   0x05, "Bluetooth Connected", "", "bool"},
    {"ha_connected",   0x06, "HA Connected", "", "bool"},
    {"can_connected",  0x07, "CAN Connected", "", "bool"}
};
#define S3_ALIAS_COUNT (sizeof(S3_ALIASES) / sizeof(S3_ALIASES[0]))

// ============================================================================
// SERVICE 4: ACTUATORS (bool + Flash) - 15 PIDs getActuatorValueByName setActuatorValueByName getActuatorValue setActuatorValue
// ============================================================================
static const PidAlias S4_ALIASES[] PROGMEM = {
    {"fan1_on",       0x00, "Ventilador 1 Insuflamento", "", "bool"},
    {"fan2_on",       0x01, "Ventilador 2 Insuflamento", "", "bool"},
    {"fan3_on",       0x02, "Ventilador 1 Exaustão", "", "bool"},
    {"light_on",      0x03, "Iluminação", "", "bool"},
    {"pump_dehum_on", 0x04, "Bomba Desumidicador", "", "bool"},
    {"pump_hum_on",   0x05, "Bomba Humidificador", "", "bool"},
    {"pump_irr_on",   0x06, "Bomba Rega", "", "bool"},
    {"hum_1_on",      0x07, "Umidificador", "", "bool"},
    {"dehum_1_on",    0x08, "Desumidificador", "", "bool"},
    {"relay_1_on",    0x09, "Relay 1", "", "bool"},
    {"relay_2_on",    0x0A, "Relay 2", "", "bool"},
    {"relay_3_on",    0x0B, "Relay 3", "", "bool"},
    {"relay_4_on",    0x0C, "Relay 4", "", "bool"},
    {"relay_5_on",    0x0D, "Relay 5", "", "bool"},
    {"relay_6_on",    0x0E, "Relay 6", "", "bool"},
    {"irrig_status",  0x0F, "Irrigação", "", "bool"} 
};
#define S4_ALIAS_COUNT (sizeof(S4_ALIASES) / sizeof(S4_ALIASES[0]))

// ============================================================================
// SERVICE 5: PWM SETTINGS (int + Flash) - 5 PIDs getValueS5ByName setValueS5ByName g etValueS5 setValueS5
// ============================================================================
static const PidAlias S5_ALIASES[] PROGMEM = {
    {"fan1_pwm",   0x00, "Ventilador 1 Insuflamento", "%", "int"},
    {"fan2_pwm",   0x01, "Ventilador 2 Insuflamento", "%", "int"},
    {"fan3_pwm",   0x02, "Ventilador 1 Exaustão",     "%", "int"},
    {"light_pwm",  0x03, "Iluminação",                "%", "int"},
    {"hum_pwm",    0x04, "Umidificador",              "%", "int"}
};
#define S5_ALIAS_COUNT (sizeof(S5_ALIASES) / sizeof(S5_ALIASES[0]))

// ============================================================================
// SERVICE 7: NETWORK SETTINGS (String + Flash) - 13 PIDs
// ============================================================================
static const PidAlias S7_ALIASES[] PROGMEM = {
    {"ssid_name",      0x00, "WIFI SSID",           "", "str"},
    {"ssid_pwd",       0x01, "WIFI Password",       "", "str"},
    {"ipaddress",      0x02, "Local IP",            "", "str"},
    {"gateway",        0x03, "Local Gateway",       "", "str"},
    {"subnet",         0x04, "SubNet",              "", "str"},
    {"ha_ip",          0x05, "HA IP",               "", "str"},
    {"ha_user",        0x06, "HA UserName",         "", "str"},
    {"ha_pwd",         0x07, "HA Password",         "", "str"},
    {"ha_device_name", 0x08, "HA Device Name",      "", "str"},
    {"owner_name",     0x09, "Owner Name",          "", "str"},
    {"user_name",      0x0A, "UserName",            "", "str"},
    {"user_pwd",       0x0B, "Password",            "", "str"},
    {"bt_name",        0x0C, "Bluetooth Name",      "", "str"}
};
#define S7_ALIAS_COUNT (sizeof(S7_ALIASES) / sizeof(S7_ALIASES[0]))

// ============================================================================
// HELPERS PARA LOOKUP (inline para eficiência)
// ============================================================================

/**
 * @brief Encontra PID por nome em uma tabela de aliases
 * @param table Ponteiro para tabela de aliases
 * @param count Número de elementos na tabela
 * @param name Nome a buscar
 * @return PID encontrado ou 0xFF se não encontrado
 */
inline uint8_t findPidByAlias(const PidAlias* table, uint8_t count, const char* name) {
    if (!name) return 0xFF;
    for (uint8_t i = 0; i < count; i++) {
        // Usar strcmp_P se as strings estiverem em PROGMEM
        #ifdef PROGMEM
        char nameBuf[64];
        strcpy_P(nameBuf, table[i].name);
        if (strcmp(name, nameBuf) == 0) return table[i].pid;
        #else
        if (strcmp(name, table[i].name) == 0) return table[i].pid;
        #endif
    }
    return 0xFF;
}

/**
 * @brief Encontra alias por PID em uma tabela
 * @param table Ponteiro para tabela de aliases
 * @param count Número de elementos na tabela
 * @param pid PID a buscar
 * @return Ponteiro para alias ou nullptr se não encontrado
 */
inline const PidAlias* findAliasByPid(const PidAlias* table, uint8_t count, uint8_t pid) {
    for (uint8_t i = 0; i < count; i++) {
        if (table[i].pid == pid) return &table[i];
    }
    return nullptr;
}

#endif // GREENHOUSE_ALIASES_
