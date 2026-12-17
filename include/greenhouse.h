#ifndef GREENHOUSE_H
#define GREENHOUSE_H

#include <Arduino.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

#include "structures.h"
#include "greenhouse_aliases.h"
#include "greenhouse_storage.h"

typedef void (*SendDataCallback)(String dest, String service, String pid, String data);

// ============================================================================
// CONSTANTES DOS SERVICOS
// ============================================================================
#define S1_PIDS_COUNT 84
#define S1_EEPROM_BASE 16384
#define S1_EEPROM_SLOT 16
#define S1_SECTOR_BASE 16384

#define S2_PIDS_COUNT 16

#define S3_PIDS_COUNT 8

#define S4_PIDS_COUNT 16
#define S4_EEPROM_BASE 12304
#define S4_EEPROM_SLOT 8
#define S4_SECTOR_BASE 12288

#define S5_PIDS_COUNT 5
#define S5_EEPROM_BASE 20496
#define S5_EEPROM_SLOT 16
#define S5_SECTOR_BASE 20480

#define S7_PIDS_COUNT 13
#define S7_EEPROM_BASE 4096
#define S7_EEPROM_SLOT 256
#define S7_MAX_STR_LEN 255
#define S7_SECTOR_BASE 4096

class Greenhouse {
private:
    uint8_t _gh_id; uint16_t _eepromBase;
    int _s1_vars[S1_PIDS_COUNT]; var_grow _s1_table[S1_PIDS_COUNT];
    float _s2_vars[S2_PIDS_COUNT]; var_grow _s2_table[S2_PIDS_COUNT];
    bool _s3_vars[S3_PIDS_COUNT]; var_grow _s3_table[S3_PIDS_COUNT]; bool _s3_lastSent[S3_PIDS_COUNT];
    bool _s4_vars[S4_PIDS_COUNT]; var_grow _s4_table[S4_PIDS_COUNT]; bool _s4_lastSent[S4_PIDS_COUNT];
    int _s5_vars[S5_PIDS_COUNT]; var_grow _s5_table[S5_PIDS_COUNT];
    String _s7_vars[S7_PIDS_COUNT]; var_grow _s7_table[S7_PIDS_COUNT];

    void _mountService1(); void _mountService2(); void _mountService3(); void _mountService4();
    void _mountService5(); void _mountService7();

    // Wrappers de persistencia — delegam para storage_ (backend injetado).
    // Se storage_ == nullptr, devolvem defaults e nao escrevem nada.
    bool _writeValue(uint32_t addr, int value);
    int  _readValue(uint32_t addr);
    bool _writeBool(uint32_t addr, bool value);
    bool _readBool(uint32_t addr);
    bool _writeString(uint32_t addr, String value);
    String _readString(uint32_t addr);
    bool _eraseSector(uint32_t addr);

    static const PidAlias* _getAlias(uint8_t service, uint8_t pid);

public:
    Greenhouse(uint8_t gh_id, uint16_t eeprom_base = S1_EEPROM_BASE);
    bool begin();

    // Service 1
    bool loadService1(); bool saveService1();
    void broadcastService1(String dest, SendDataCallback callback);
    void broadcastService1ByName(String dest, SendDataCallback callback);
    void debugPrintService1() const; bool factoryResetService1();
    bool setValueS1(uint8_t pid, int value);
    int  getValueS1(uint8_t pid) const;
    bool setValueS1ByName(const char* name, int value);
    int  getValueS1ByName(const char* name) const;

    // Service 2
    bool setSensorValue(uint8_t pid, float value);
    float getSensorValue(uint8_t pid) const;
    void broadcastService2(String dest, SendDataCallback callback);
    void broadcastService2ByName(String dest, SendDataCallback callback);
    void debugPrintService2() const;
    bool setSensorValueByName(const char* name, float value);
    float getSensorValueByName(const char* name) const;

    // Service 3
    bool setStatusValue(uint8_t pid, bool value);
    bool getStatusValue(uint8_t pid) const;
    void broadcastService3(String dest, SendDataCallback callback, bool deltaOnly = true);
    void broadcastService3ByName(String dest, SendDataCallback callback, bool deltaOnly = true);
    void debugPrintService3() const;
    bool setStatusValueByName(const char* name, bool value);
    bool getStatusValueByName(const char* name) const;

    // Service 4
    bool setActuatorValue(uint8_t pid, bool value, bool saveToFlash = false);
    bool getActuatorValue(uint8_t pid) const;
    bool loadService4(); bool saveService4();
    void broadcastService4(String dest, SendDataCallback callback, bool deltaOnly = true);
    void broadcastService4ByName(String dest, SendDataCallback callback, bool deltaOnly = true);
    void debugPrintService4() const; bool factoryResetService4();
    bool setActuatorValueByName(const char* name, bool value, bool saveToFlash = false);
    bool getActuatorValueByName(const char* name) const;

    // Service 5
    bool loadService5(); bool saveService5();
    void broadcastService5(String dest, SendDataCallback callback);
    void broadcastService5ByName(String dest, SendDataCallback callback);
    void debugPrintService5() const;
    bool setValueS5(uint8_t pid, int value);
    int  getValueS5(uint8_t pid) const;
    bool setValueS5ByName(const char* name, int value);
    int  getValueS5ByName(const char* name) const;

    // Service 7 (strings)
    bool loadService7(); bool saveService7();
    void broadcastService7(String dest, SendDataCallback callback);
    void broadcastService7ByName(String dest, SendDataCallback callback);
    void debugPrintService7() const;
    bool setValueS7(uint8_t pid, String value);
    String getValueS7(uint8_t pid) const;
    bool setValueS7ByName(const char* name, String value);
    String getValueS7ByName(const char* name) const;

    // API unificada
    bool setValue(uint8_t service, uint8_t pid, int value);
    int  getValue(uint8_t service, uint8_t pid) const;
    bool setValueByName(uint8_t service, const char* name, int value);
    int  getValueByName(uint8_t service, const char* name) const;

    // Metadados
    const char* getDescription(uint8_t service, uint8_t pid) const;
    const char* getDescription(uint8_t service, const char* name) const;
    const char* getUnit(uint8_t service, uint8_t pid) const;
    const char* getType(uint8_t service, uint8_t pid) const;

    // Legado
    int* getPidPointer(uint8_t service, uint8_t pid);
    var_grow* getServiceTable(uint8_t service);

    // Storage injetavel (backend concreto em main.cpp)
    void setStorage(GreenhouseStorage* storage);

    // Carrega todos os PIDs conhecidos via storage_ (no-op no ESP32 Null).
    void loadAll();

    // Ponto de entrada unico para o parser UART.
    bool setValueByServicePID(uint8_t service, uint16_t pid,
                              const char* value_str);

    // Leitura simetrica (para envio de estado / eco).
    bool getValueByServicePID(uint8_t service, uint16_t pid,
                              char* out, size_t out_len) const;

protected:
    GreenhouseStorage* storage_ = nullptr;

    // Mantido por compatibilidade de API. No-op: a persistencia real
    // acontece dentro dos wrappers _writeX chamados pelos setters/saveServiceX.
    virtual void persist(uint16_t pid, const char* value_str);
};

#endif // GREENHOUSE_H