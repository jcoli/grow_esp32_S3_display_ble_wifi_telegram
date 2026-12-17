#include "greenhouse.h"
#include <string.h>
#include <stdlib.h>

// --- Construtor ---
Greenhouse::Greenhouse() : count(0), alarm_acked(0) {
    memset(table, 0, sizeof(table));
}

// --- Inicialização ---
bool Greenhouse::begin() {
    // ESP32-S3 é RAM-Only: a verdade mora no STM32, o S3 apenas espelha.
    // Nenhuma chamada a NVS/Preferences é feita aqui.
    memset(table, 0, sizeof(table));
    count = 0;
    alarm_acked = 0;
    return true;
}

// --- Stubs de persistência (RAM-Only) ---
bool Greenhouse::saveService(uint8_t service) { (void)service; return true;  }
bool Greenhouse::loadService(uint8_t service) { (void)service; return true;  }
bool Greenhouse::saveAll()                    { return true;  }
bool Greenhouse::loadAll()                    { return true;  }
bool Greenhouse::_writeValue(const var_grow* v) { (void)v; return true;  }
bool Greenhouse::_readValue (var_grow* v)       { (void)v; return false; }

// --- Helpers internos ---
static inline uint32_t gh_make_key(uint8_t service, int32_t pid) {
    return ((uint32_t)service << 16) | ((uint32_t)pid & 0xFFFFu);
}

var_grow* Greenhouse::find(uint8_t service, int32_t pid) {
    const uint32_t k = gh_make_key(service, pid);
    for (uint16_t i = 0; i < count; i++) {
        if (table[i].valid && table[i].key == k) return &table[i];
    }
    return nullptr;
}

var_grow* Greenhouse::findOrCreate(uint8_t service, int32_t pid, uint8_t type) {
    var_grow* v = find(service, pid);
    if (v) {
        v->type = type;  // permite troca de tipo em runtime (S2<->S7 etc.)
        return v;
    }
    if (count >= GH_MAX_VARS) return nullptr;
    v = &table[count++];
    memset(v, 0, sizeof(*v));
    v->key   = gh_make_key(service, pid);
    v->type  = type;
    v->valid = true;
    v->last_update_ms = millis();
    return v;
}

// --- Setters ---
bool Greenhouse::setInt(uint8_t service, int32_t pid, int32_t value) {
    // Serial.printf("Greenhouse::setInt: %u,%ld,%ld\n",
    //               (unsigned)service, (long)pid, (long)value);
    // Serial.print(service+",");
    // Serial.print(pid+",");
    // Serial.println(value);
    var_grow* v = findOrCreate(service, pid, GH_TYPE_INT);
    if (!v) return false;
    v->i_val = value;
    v->last_update_ms = millis();
    return true;
}

bool Greenhouse::setFloat(uint8_t service, int32_t pid, float value) {
    // Serial.printf("Greenhouse::setFloat: %u,%ld,%.3f\n",
    //               (unsigned)service, (long)pid, (double)value);
    // Serial.print(service+",");
    // Serial.print(pid+",");
    // Serial.println(value);
    var_grow* v = findOrCreate(service, pid, GH_TYPE_FLOAT);
    if (!v) return false;
    v->f_val = value;
    v->last_update_ms = millis();
    return true;
}

bool Greenhouse::setBool(uint8_t service, int32_t pid, bool value) {
    // Serial.printf("Greenhouse::setBool: %u,%ld,%d\n",
    //               (unsigned)service, (long)pid, value ? 1 : 0);
    // Serial.print(service+",");
    // Serial.print(pid+",");
    // Serial.println(value);
    var_grow* v = findOrCreate(service, pid, GH_TYPE_BOOL);
    if (!v) return false;
    v->b_val = value;
    v->last_update_ms = millis();
    return true;
}

bool Greenhouse::setString(uint8_t service, int32_t pid, const char* value) {
//    Serial.printf("Greenhouse::setString: %u,%ld,'%s'\n",
//                   (unsigned)service, (long)pid, value);
    // Serial.print(service+",");
    // Serial.print(pid+",");
    // Serial.println(value);
    if (!value) return false;
    var_grow* v = findOrCreate(service, pid, GH_TYPE_STRING);
    if (!v) return false;
    strncpy(v->s_val, value, GH_STR_MAX_LEN - 1);
    v->s_val[GH_STR_MAX_LEN - 1] = '\0';
    v->last_update_ms = millis();
    return true;
}

// --- Getters com coerção de tipo ---
int32_t Greenhouse::getInt(uint8_t service, int32_t pid, int32_t def) {
    var_grow* v = find(service, pid);
    if (!v) return def;
    switch (v->type) {
        case GH_TYPE_FLOAT:  return (int32_t)v->f_val;
        case GH_TYPE_BOOL:   return v->b_val ? 1 : 0;
        case GH_TYPE_STRING: return (int32_t)atol(v->s_val);
        default:             return v->i_val;
    }
}

float Greenhouse::getFloat(uint8_t service, int32_t pid, float def) {
    var_grow* v = find(service, pid);
    if (!v) return def;
    switch (v->type) {
        case GH_TYPE_INT:    return (float)v->i_val;
        case GH_TYPE_BOOL:   return v->b_val ? 1.0f : 0.0f;
        case GH_TYPE_STRING: return (float)atof(v->s_val);
        default:             return v->f_val;
    }
}

bool Greenhouse::getBool(uint8_t service, int32_t pid, bool def) {
    var_grow* v = find(service, pid);
    if (!v) return def;
    switch (v->type) {
        case GH_TYPE_FLOAT:  return v->f_val != 0.0f;
        case GH_TYPE_INT:    return v->i_val != 0;
        case GH_TYPE_STRING: return (atol(v->s_val) != 0);
        default:             return v->b_val;
    }
}

const char* Greenhouse::getString(uint8_t service, int32_t pid, const char* def) {
    var_grow* v = find(service, pid);
    if (!v || v->type != GH_TYPE_STRING) return def;
    return v->s_val;
}

// --- Service 8 - Alarmes ---
void Greenhouse::setAlarmValue(int32_t pid, int32_t value) {
    // Apenas as máscaras (0 e 1) vêm do STM32.
    // O PID 2 (ack_cmd) é comando de saída (UI -> STM32) via gh.alarm_acked.
    if (pid == ALARM_PID_ACTIVE_MASK || pid == ALARM_PID_ACKED_MASK) {
        setInt(8, pid, value);
    }
}

bool Greenhouse::alarm_has_active() {
    var_grow* v = find(8, ALARM_PID_ACTIVE_MASK);
    return v && (v->i_val != 0);
}

bool Greenhouse::alarm_has_unacked() {
    var_grow* va = find(8, ALARM_PID_ACTIVE_MASK);
    if (!va || va->i_val == 0) return false;

    var_grow* vk = find(8, ALARM_PID_ACKED_MASK);
    const uint32_t active = (uint32_t)va->i_val;
    const uint32_t acked  = vk ? (uint32_t)vk->i_val : 0u;

    // "Não reconhecido" = há bit ativo que não está no acked_mask
    return (active & ~acked) != 0u;
}