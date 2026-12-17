#ifndef GREENHOUSE_H
#define GREENHOUSE_H

#include <Arduino.h>
#include <stdint.h>
#include <stdbool.h>

#include "greenhouse_storage.h"

// --- Limites da tabela ---
#define GH_MAX_VARS     128
#define GH_STR_MAX_LEN  64

// --- Tipos de variáveis ---
enum gh_var_type_t {
    GH_TYPE_NONE   = 0,
    GH_TYPE_INT    = 1,
    GH_TYPE_FLOAT  = 2,
    GH_TYPE_BOOL   = 3,
    GH_TYPE_STRING = 4
};

// --- PIDs do Service 8 (Alarmes) ---
enum gh_alarm_pid_t {
    ALARM_PID_ACTIVE_MASK = 0,  // bitmask de alarmes ativos (STM32 -> S3)
    ALARM_PID_ACKED_MASK  = 1,  // bitmask de alarmes reconhecidos (STM32 -> S3)
    ALARM_PID_ACK_CMD     = 2   // comando de reconhecimento (S3 -> STM32)
};

// --- Estrutura da tabela de variáveis (declarada aqui por design) ---
struct var_grow {
    uint32_t key;                    // (service << 16) | pid
    uint8_t  type;                   // gh_var_type_t
    int32_t  i_val;
    float    f_val;
    bool     b_val;
    char     s_val[GH_STR_MAX_LEN];
    uint32_t last_update_ms;
    bool     valid;
};

class Greenhouse {
public:
    Greenhouse();

    bool begin();

    // --- Persistência (stubs RAM-Only) ---
    bool saveService(uint8_t service);
    bool loadService(uint8_t service);
    bool saveAll();
    bool loadAll();

    // --- Escrita ---
    bool setInt(uint8_t service, int32_t pid, int32_t value);
    bool setFloat(uint8_t service, int32_t pid, float value);
    bool setBool(uint8_t service, int32_t pid, bool value);
    bool setString(uint8_t service, int32_t pid, const char* value);

    // --- Leitura ---
    int32_t     getInt(uint8_t service, int32_t pid, int32_t def = 0);
    float       getFloat(uint8_t service, int32_t pid, float def = 0.0f);
    bool        getBool(uint8_t service, int32_t pid, bool def = false);
    const char* getString(uint8_t service, int32_t pid, const char* def = "");

    // --- Service 8 - Alarmes ---
    void setAlarmValue(int32_t pid, int32_t value);
    bool alarm_has_active();
    bool alarm_has_unacked();

    // PID de comando de reconhecimento:
    // UI escreve 1 -> loop UART envia ao STM32 -> loop UART zera.
    volatile int32_t alarm_acked;

    // Debug
    uint16_t getVarCount() const { return count; }

private:
    var_grow table[GH_MAX_VARS];
    uint16_t count;

    var_grow* find(uint8_t service, int32_t pid);
    var_grow* findOrCreate(uint8_t service, int32_t pid, uint8_t type);

    // Stubs internos de persistência
    bool _writeValue(const var_grow* v);
    bool _readValue(var_grow* v);
};

#endif // GREENHOUSE_H