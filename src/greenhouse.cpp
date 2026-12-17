/**
Version: 1a
Tecnocoli - 04/2026
jcoli - Jeferson Coli - jcoli@tecnocoli.com.br
STM32F407VET6 - Grown
**/

#include "greenhouse.h"

// NOTA: nao incluir "eprom.h" aqui. Toda a persistencia acontece via
// storage_->xxx(...). O backend concreto (Flash no STM32, Null no ESP32)
// e injetado em main.cpp por gh.setStorage(...).


// ============================================================================
// CONSTRUTOR
// ============================================================================
Greenhouse::Greenhouse(uint8_t gh_id, uint16_t eeprom_base)
    : _gh_id(gh_id), _eepromBase(eeprom_base) {
    for (uint8_t i = 0; i < S1_PIDS_COUNT; i++) { _s1_vars[i] = 0; _s1_table[i].pid = 0xFF; }
    for (uint8_t i = 0; i < S2_PIDS_COUNT; i++) { _s2_vars[i] = 0.0f; _s2_table[i].pid = 0xFF; }
    for (uint8_t i = 0; i < S3_PIDS_COUNT; i++) { _s3_vars[i] = false; _s3_table[i].pid = 0xFF; _s3_lastSent[i] = false; }
    for (uint8_t i = 0; i < S4_PIDS_COUNT; i++) { _s4_vars[i] = false; _s4_table[i].pid = 0xFF; _s4_lastSent[i] = false; }
    for (uint8_t i = 0; i < S5_PIDS_COUNT; i++) { _s5_vars[i] = 0; _s5_table[i].pid=0xFF;}
    for (uint8_t i = 0; i < S7_PIDS_COUNT; i++) { _s7_vars[i] = ""; _s7_table[i].pid = 0xFF; }
}

bool Greenhouse::begin() {
    _mountService1(); _mountService2(); _mountService3(); _mountService4(); _mountService5(); _mountService7();
    loadService1(); loadService4(); loadService5(); loadService7();
    Serial.printf("[GH%d] Services 1-5 montados com aliases\n", _gh_id);
    return true;
}

// ============================================================================
// LOOKUP HELPER
// ============================================================================
const PidAlias* Greenhouse::_getAlias(uint8_t service, uint8_t pid) {
    const PidAlias* table = nullptr; uint8_t count = 0;
    switch (service) {
        case 0x01: table = S1_ALIASES; count = S1_ALIAS_COUNT; break;
        case 0x02: table = S2_ALIASES; count = S2_ALIAS_COUNT; break;
        case 0x03: table = S3_ALIASES; count = S3_ALIAS_COUNT; break;
        case 0x04: table = S4_ALIASES; count = S4_ALIAS_COUNT; break;
        case 0x05: table = S5_ALIASES; count = S5_ALIAS_COUNT; break;
        case 0x07: table = S7_ALIASES; count = S7_ALIAS_COUNT; break;
        default: return nullptr;
    }
    return findAliasByPid(table, count, pid);
}

// ============================================================================
// MÉTODOS DE METADADOS
// ============================================================================
const char* Greenhouse::getDescription(uint8_t service, uint8_t pid) const {
    const PidAlias* alias = _getAlias(service, pid);
    return alias ? alias->description : "Unknown";
}

const char* Greenhouse::getDescription(uint8_t service, const char* name) const {
    const PidAlias* table = nullptr; uint8_t count = 0;
    switch (service) {
        case 0x01: table = S1_ALIASES; count = S1_ALIAS_COUNT; break;
        case 0x02: table = S2_ALIASES; count = S2_ALIAS_COUNT; break;
        case 0x03: table = S3_ALIASES; count = S3_ALIAS_COUNT; break;
        case 0x04: table = S4_ALIASES; count = S4_ALIAS_COUNT; break;
        case 0x05: table = S5_ALIASES; count = S5_ALIAS_COUNT; break;
        case 0x07: table = S7_ALIASES; count = S7_ALIAS_COUNT; break;
        default: return "Unknown";
    }
    uint8_t pid = findPidByAlias(table, count, name);
    return (pid != 0xFF) ? getDescription(service, pid) : "Unknown";
}

const char* Greenhouse::getUnit(uint8_t service, uint8_t pid) const {
    const PidAlias* alias = _getAlias(service, pid);
    return alias ? alias->unit : "";
}

const char* Greenhouse::getType(uint8_t service, uint8_t pid) const {
    const PidAlias* alias = _getAlias(service, pid);
    return alias ? alias->type : "unknown";
}

// ============================================================================
// MONTAGEM DOS SERVIÇOS (usando aliases para descrição)
// ============================================================================
void Greenhouse::_mountService1() {
    for (uint8_t i = 0; i < S1_PIDS_COUNT && i < S1_ALIAS_COUNT; i++) {
        _s1_table[i].pid = S1_ALIASES[i].pid;
        _s1_table[i].service = 0x01; _s1_table[i].device = 0x0F;
        _s1_table[i].descr = S1_ALIASES[i].description;
        _s1_table[i].eprom_address = S1_EEPROM_BASE + (i * S1_EEPROM_SLOT);
        _s1_table[i].eprom_size = S1_EEPROM_SLOT;
        _s1_table[i].var_int = &_s1_vars[i];
    }
}

void Greenhouse::_mountService2() {
    for (uint8_t i = 0; i < S2_PIDS_COUNT && i < S2_ALIAS_COUNT; i++) {
        _s2_table[i].pid = S2_ALIASES[i].pid;
        _s2_table[i].service = 0x02; _s2_table[i].device = 0x0F;
        _s2_table[i].descr = S2_ALIASES[i].description;
        _s2_table[i].eprom_address = 0; _s2_table[i].eprom_size = 0;
        _s2_table[i].var_int = nullptr;
    }
}

void Greenhouse::_mountService3() {
    for (uint8_t i = 0; i < S3_PIDS_COUNT && i < S3_ALIAS_COUNT; i++) {
        _s3_table[i].pid = S3_ALIASES[i].pid;
        _s3_table[i].service = 0x03; _s3_table[i].device = 0x0F;
        _s3_table[i].descr = S3_ALIASES[i].description;
        _s3_table[i].eprom_address = 0; _s3_table[i].eprom_size = 0;
        _s3_table[i].var_int = nullptr;
    }
}

void Greenhouse::_mountService4() {
    for (uint8_t i = 0; i < S4_PIDS_COUNT && i < S4_ALIAS_COUNT; i++) {
        _s4_table[i].pid = S4_ALIASES[i].pid;
        _s4_table[i].service = 0x04; _s4_table[i].device = 0x0F;
        _s4_table[i].descr = S4_ALIASES[i].description;
        _s4_table[i].eprom_address = S4_EEPROM_BASE + (i * S4_EEPROM_SLOT);
        _s4_table[i].eprom_size = S4_EEPROM_SLOT;
        _s4_table[i].var_int = reinterpret_cast<int*>(&_s4_vars[i]);
    }
}

void Greenhouse::_mountService5() {
    for (uint8_t i = 0; i < S5_PIDS_COUNT; i++) {
        _s5_table[i].pid = S5_ALIASES[i].pid;
        _s5_table[i].service = 0x05; _s5_table[i].device = 0x0F;
        _s5_table[i].descr = S5_ALIASES[i].description;
        _s5_table[i].eprom_address = S5_EEPROM_BASE + (i * S5_EEPROM_SLOT);
        _s5_table[i].eprom_size = S5_EEPROM_SLOT;
        _s5_table[i].var_int = &_s5_vars[i];
    }
}

void Greenhouse::_mountService7() {
    for (uint8_t i = 0; i < S7_PIDS_COUNT; i++) {
        _s7_table[i].pid = S7_ALIASES[i].pid;
        _s7_table[i].service = 0x07; _s7_table[i].device = 0x0F;
        _s7_table[i].descr = S7_ALIASES[i].description;
        _s7_table[i].eprom_address = S7_EEPROM_BASE + (i * S7_EEPROM_SLOT);
        _s7_table[i].eprom_size = S7_EEPROM_SLOT;
        _s7_table[i].var_int = nullptr;
    }
}

// ============================================================================
// WRAPPERS DE PERSISTENCIA — delegam para storage_ (backend injetado)
//
// O backend concreto (GreenhouseStorageFlash no STM32, GreenhouseStorageNull
// no ESP32) decide como gravar/ler. Se storage_ == nullptr, os wrappers
// devolvem defaults e nao escrevem nada (RAM-Only efetivo).
// ============================================================================
bool Greenhouse::_writeValue(uint32_t addr, int value) {
    if (!storage_) return false;
    return storage_->writeShort(addr, static_cast<int16_t>(value));
}

int Greenhouse::_readValue(uint32_t addr) {
    if (!storage_) return 0;
    return static_cast<int>(storage_->readShort(addr));
}

bool Greenhouse::_writeBool(uint32_t addr, bool value) {
    if (!storage_) return false;
    return storage_->writeByte(addr, value ? 1 : 0);
}

bool Greenhouse::_readBool(uint32_t addr) {
    if (!storage_) return false;
    return storage_->readByte(addr) != 0;
}

bool Greenhouse::_writeString(uint32_t addr, String value) {
    if (!storage_) return false;
    return storage_->writeString(addr, value);
}

String Greenhouse::_readString(uint32_t addr) {
    if (!storage_) return String("");
    return storage_->readString(addr);
}

bool Greenhouse::_eraseSector(uint32_t addr) {
    if (!storage_) return false;
    return storage_->eraseSector(addr);
}

// ============================================================================
// SERVICE 1: API + BROADCAST
// ============================================================================
bool Greenhouse::loadService1() {
    for (uint8_t i = 0; i < S1_ALIAS_COUNT; i++){
        _s1_vars[i] = _readValue(_s1_table[i].eprom_address);
    }
    return true;
}

bool Greenhouse::saveService1() {
    delay(500);
    if (!_eraseSector(S1_SECTOR_BASE)) { Serial.println("Erase failed!"); return false; }
    delay(20);
    for (uint8_t i = 0; i < S1_PIDS_COUNT; i++) {
        if (!_writeValue(_s1_table[i].eprom_address, _s1_vars[i])) return false;
        delay(5);
    }
    loadService1();
    return true;
}

void Greenhouse::broadcastService1(String dest, SendDataCallback callback) {
    if (!callback) return;
    for (uint8_t i = 0; i < S1_ALIAS_COUNT; i++) {
        String dataStr = String(_s1_vars[i]);
        String svcStr = String(1);
        String pidStr = String(i);
        svcStr.toUpperCase();
        pidStr.toUpperCase();
        callback(dest, svcStr, pidStr, dataStr); delay(100);
    }
}

void Greenhouse::broadcastService1ByName(String dest, SendDataCallback callback) {
    if (!callback) return;
    for (uint8_t i = 0; i < S1_ALIAS_COUNT; i++) {
        String dataStr = String(_s1_vars[i]);
        String svcStr = String(0x01, HEX);
        String nameStr = String(S1_ALIASES[i].name);
        svcStr.toUpperCase();
        callback(dest, svcStr, nameStr, dataStr); delay(100);
    }
}

void Greenhouse::debugPrintService1() const {
    Serial.printf("\n[GH%d] === SERVICE 1 ===\n", _gh_id);
    for (uint8_t i = 0; i < S1_ALIAS_COUNT; i++) {
        Serial.printf("  0x%02X | %-25s | %5d %s  # %s\n",
                     S1_ALIASES[i].pid, S1_ALIASES[i].name, _s1_vars[i],
                     S1_ALIASES[i].unit, S1_ALIASES[i].description);
    }
}

bool Greenhouse::factoryResetService1() {
    Serial.printf("factoryReset");
    if (!_eraseSector(S1_SECTOR_BASE)) return false;
    delay(20);
    for (uint8_t i = 0; i < S1_PIDS_COUNT; i++) _s1_vars[i] = 0;
    return true;
}

bool Greenhouse::setValueS1(uint8_t pid, int value) {
    if (pid > S1_ALIAS_COUNT) return false;
    _s1_vars[pid] = value;
    return true;
}

bool Greenhouse::setValueS1ByName(const char* name, int value) {
    uint8_t pid = findPidByAlias(S1_ALIASES, S1_ALIAS_COUNT, name);
    if (pid == 0xFF) { Serial.printf("[GH] Alias nao encontrado: %s\n", name); return false; }
    return setValueS1(pid, value);
}

int Greenhouse::getValueS1(uint8_t pid) const {
    return (pid < S1_ALIAS_COUNT) ? _s1_vars[pid] : 0;
}

int Greenhouse::getValueS1ByName(const char* name) const {
    uint8_t pid = findPidByAlias(S1_ALIASES, S1_ALIAS_COUNT, name);
    return (pid != 0xFF) ? getValueS1(pid) : 0;
}

// ============================================================================
// SERVICE 2: API + BROADCAST
// ============================================================================
bool Greenhouse::setSensorValue(uint8_t pid, float value) {
    if (pid > S2_ALIAS_COUNT) return false;
    _s2_vars[pid] = value; return true;
}

float Greenhouse::getSensorValue(uint8_t pid) const {
    return (pid < S2_ALIAS_COUNT) ? _s2_vars[pid] : 0.0f;
}

void Greenhouse::broadcastService2(String dest, SendDataCallback callback) {
    if (!callback) return;
    for (uint8_t i = 0; i < S2_ALIAS_COUNT; i++) {
        String dataStr = String(_s2_vars[i], 2);
        String svcStr = String(2), pidStr = String(i);
        svcStr.toUpperCase();
        pidStr.toUpperCase();
        callback(dest, svcStr, pidStr, dataStr);
        delay(50);
    }
}

void Greenhouse::broadcastService2ByName(String dest, SendDataCallback callback) {
    if (!callback) return;
    for (uint8_t i = 0; i < S2_ALIAS_COUNT; i++) {
        if (S2_ALIASES[i].pid > 0x09 && S2_ALIASES[i].pid < 0xF0) continue;
        String dataStr = String(_s2_vars[i], 2);
        String svcStr = String(0x02, HEX);
        String pidStr = String(S2_ALIASES[i].name);
        svcStr.toUpperCase();
        callback(dest, svcStr, pidStr, dataStr); delay(50);
    }
}

void Greenhouse::debugPrintService2() const {
    Serial.printf("\n[GH%d] === SERVICE 2 (Sensores) ===\n", _gh_id);
    for (uint8_t i = 0; i < S2_ALIAS_COUNT; i++) {
        Serial.printf("  0x%02X | %-15s | %6.2f %s  # %s\n",
                     S2_ALIASES[i].pid, S2_ALIASES[i].name, _s2_vars[i],
                     S2_ALIASES[i].unit, S2_ALIASES[i].description);
    }
}

bool Greenhouse::setSensorValueByName(const char* name, float value) {
    uint8_t pid = findPidByAlias(S2_ALIASES, S2_ALIAS_COUNT, name);
    if (pid == 0xFF) { Serial.printf("[GH] Alias nao encontrado: %s\n", name); return false; }
    return setSensorValue(pid, value);
}

float Greenhouse::getSensorValueByName(const char* name) const {
    uint8_t pid = findPidByAlias(S2_ALIASES, S2_ALIAS_COUNT, name);
    return (pid != 0xFF) ? getSensorValue(pid) : 0.0f;
}

// ============================================================================
// SERVICE 3: API + BROADCAST
// ============================================================================
bool Greenhouse::setStatusValue(uint8_t pid, bool value) {
    if (pid > S3_ALIAS_COUNT) return false;
    _s3_vars[pid] = value; return true;
}

bool Greenhouse::getStatusValue(uint8_t pid) const {
    return (pid < S3_ALIAS_COUNT) ? _s3_vars[pid] : false;
}

void Greenhouse::broadcastService3(String dest, SendDataCallback callback, bool deltaOnly) {
    if (!callback) return;
    for (uint8_t pid = 0; pid < S3_ALIAS_COUNT; pid++) {
        bool currentValue = _s3_vars[pid];
        String dataStr = String(currentValue ? 1 : 0);
        String svcStr = String(3), pidStr = String(pid);
        svcStr.toUpperCase();
        pidStr.toUpperCase();
        callback(dest, svcStr, pidStr, dataStr);
        _s3_lastSent[pid] = currentValue;
        delay(30);
    }
}

void Greenhouse::broadcastService3ByName(String dest, SendDataCallback callback, bool deltaOnly) {
    if (!callback) return;
    for (uint8_t i = 0; i < S3_ALIAS_COUNT; i++) {
        bool currentValue = _s3_vars[i];
        String dataStr = String(currentValue ? 1 : 0);
        String svcStr = String(3);
        String nameStr = String(S3_ALIASES[i].name);
        svcStr.toUpperCase();
        callback(dest, svcStr, nameStr, dataStr);
        _s3_lastSent[i] = currentValue; delay(30);
    }
}

void Greenhouse::debugPrintService3() const {
    Serial.printf("\n[GH%d] === SERVICE 3 (Status) ===\n", _gh_id);
    for (uint8_t i = 0; i < S3_ALIAS_COUNT; i++) {
        Serial.printf("  0x%02X | %-20s | %s  # %s\n",
                     S3_ALIASES[i].pid, S3_ALIASES[i].name,
                     _s3_vars[i] ? "ON " : "OFF", S3_ALIASES[i].description);
    }
}

bool Greenhouse::setStatusValueByName(const char* name, bool value) {
    uint8_t pid = findPidByAlias(S3_ALIASES, S3_ALIAS_COUNT, name);
    if (pid == 0xFF) { Serial.printf("[GH] Alias nao encontrado: %s\n", name); return false; }
    return setStatusValue(pid, value);
}

bool Greenhouse::getStatusValueByName(const char* name) const {
    uint8_t pid = findPidByAlias(S3_ALIASES, S3_ALIAS_COUNT, name);
    return (pid != 0xFF) ? getStatusValue(pid) : false;
}

// ============================================================================
// SERVICE 4: API + BROADCAST
// ============================================================================
bool Greenhouse::setActuatorValue(uint8_t pid, bool value, bool saveToFlash) {
    if (pid > S4_ALIAS_COUNT) return false;
    _s4_vars[pid] = value;
    if (saveToFlash) return _writeBool(_s4_table[pid].eprom_address, value);
    return true;
}

bool Greenhouse::getActuatorValue(uint8_t pid) const {
    return (pid < S4_ALIAS_COUNT) ? _s4_vars[pid] : false;
}

bool Greenhouse::loadService4() {
    for (uint8_t i = 0; i < S4_ALIAS_COUNT; i++) _s4_vars[i] = _readBool(_s4_table[i].eprom_address);
    return true;
}

bool Greenhouse::saveService4() {
    bool ok = true;
    for (uint8_t i = 0; i < S4_ALIAS_COUNT; i++)
        if (!_writeBool(_s4_table[i].eprom_address, _s4_vars[i])) ok = false;
    loadService4();
    return ok;
}

void Greenhouse::broadcastService4(String dest, SendDataCallback callback, bool deltaOnly) {
    if (!callback) return;
    for (uint8_t pid = 0; pid < S4_ALIAS_COUNT; pid++) {
        bool currentValue = _s4_vars[pid];
        String dataStr = String(currentValue ? 1 : 0);
        String svcStr = String(4), pidStr = String(pid);
        svcStr.toUpperCase();
        pidStr.toUpperCase();
        callback(dest, svcStr, pidStr, dataStr); _s4_lastSent[pid] = currentValue;
        delay(30);
    }
}

void Greenhouse::broadcastService4ByName(String dest, SendDataCallback callback, bool deltaOnly) {
    if (!callback) return;
    for (uint8_t i = 0; i < S4_ALIAS_COUNT; i++) {
        bool currentValue = _s4_vars[i];
        String dataStr = String(currentValue ? 1 : 0);
        String svcStr = String(0x04, HEX);
        String nameStr = String(S4_ALIASES[i].name);
        svcStr.toUpperCase();
        callback(dest, svcStr, nameStr, dataStr);
        _s4_lastSent[i] = currentValue;
        delay(30);
    }
}

void Greenhouse::debugPrintService4() const {
    Serial.printf("\n[GH%d] === SERVICE 4 (Atuadores) ===\n", _gh_id);
    for (uint8_t i = 0; i < S4_ALIAS_COUNT; i++) {
        Serial.printf("  0x%02X | %-15s | %s @ 0x%04X  # %s\n",
                     S4_ALIASES[i].pid, S4_ALIASES[i].name,
                     _s4_vars[i] ? "ON " : "OFF", _s4_table[i].eprom_address,
                     S4_ALIASES[i].description);
    }
}

bool Greenhouse::factoryResetService4() {
    for (uint8_t i = 0; i < S4_ALIAS_COUNT; i++) {
        if (!_writeBool(_s4_table[i].eprom_address, false)) return false;
        _s4_vars[i] = false;
    }
    Serial.println("[GH] Service 4 factory reset concluido.");
    return true;
}

bool Greenhouse::setActuatorValueByName(const char* name, bool value, bool saveToFlash) {
    uint8_t pid = findPidByAlias(S4_ALIASES, S4_ALIAS_COUNT, name);
    if (pid == 0xFF) { Serial.printf("[GH] Alias nao encontrado: %s\n", name); return false; }
    return setActuatorValue(pid, value, saveToFlash);
}

bool Greenhouse::getActuatorValueByName(const char* name) const {
    uint8_t pid = findPidByAlias(S4_ALIASES, S4_ALIAS_COUNT, name);
    return (pid != 0xFF) ? getActuatorValue(pid) : false;
}

// ============================================================================
// SERVICE 5: API + BROADCAST
// ============================================================================
bool Greenhouse::loadService5() {
    for (uint8_t i = 0; i < S5_ALIAS_COUNT; i++) _s5_vars[i] = _readValue(_s5_table[i].eprom_address);
    return true;
}

bool Greenhouse::saveService5() {
    if (!_eraseSector(S5_SECTOR_BASE)) return false;
    delay(15);
    for (uint8_t i = 0; i < S5_ALIAS_COUNT; i++)
        if (!_writeValue(_s5_table[i].eprom_address, _s5_vars[i])) return false;
    loadService5();
    return true;
}

void Greenhouse::broadcastService5(String dest, SendDataCallback callback) {
    if (!callback) return;
    for (uint8_t i = 0; i < S5_ALIAS_COUNT; i++) {
        String dataStr = String(_s5_vars[i]);
        String svcStr = String(5), pidStr = String(i);
        svcStr.toUpperCase();
        pidStr.toUpperCase();
        if (dataStr.toInt() > 100) dataStr = "0";
        callback(dest, svcStr, pidStr, dataStr);
        delay(100);
    }
}

void Greenhouse::broadcastService5ByName(String dest, SendDataCallback callback) {
    if (!callback) return;
    for (uint8_t i = 0; i < S5_ALIAS_COUNT; i++) {
        String dataStr = String(_s5_vars[i]);
        String svcStr = String(0x05, HEX), nameStr = String(S5_ALIASES[i].name);
        svcStr.toUpperCase();
        callback(dest, svcStr, nameStr, dataStr); delay(100);
    }
}

void Greenhouse::debugPrintService5() const {
    Serial.printf("\n[GH%d] === SERVICE 5 (PWM) ===\n", _gh_id);
    for (uint8_t i = 0; i < S5_ALIAS_COUNT; i++)
        Serial.printf("  0x%02X | %-12s | %3d %s  # %s\n", S5_ALIASES[i].pid, S5_ALIASES[i].name, _s5_vars[i], S5_ALIASES[i].unit, S5_ALIASES[i].description);
}

bool Greenhouse::setValueS5(uint8_t pid, int value) {
    if (pid > S5_PIDS_COUNT) return false;
    if (value < 0 || value > 255) return false;
    _s5_vars[pid] = value;
    return true;
}

int Greenhouse::getValueS5(uint8_t pid) const { return (pid < S5_PIDS_COUNT) ? _s5_vars[pid] : 0; }

bool Greenhouse::setValueS5ByName(const char* name, int value) {
    uint8_t pid = findPidByAlias(S5_ALIASES, S5_ALIAS_COUNT, name);
    if (pid == 0xFF) { Serial.printf("[GH] Alias nao encontrado: %s\n", name); return false; }
    return setValueS5(pid, value);
}

int Greenhouse::getValueS5ByName(const char* name) const {
    uint8_t pid = findPidByAlias(S5_ALIASES, S5_ALIAS_COUNT, name);
    return (pid != 0xFF) ? getValueS5(pid) : 0;
}

// ============================================================================
// SERVICE 7: API + BROADCAST
// ============================================================================
bool Greenhouse::loadService7() {
    for (uint8_t i = 0; i < S7_ALIAS_COUNT; i++){
        _s7_vars[i] = _readString(_s7_table[i].eprom_address);
    }
    return true;
}

bool Greenhouse::saveService7() {
    if (!_eraseSector(S7_SECTOR_BASE)) { Serial.println("Erase failed!"); return false; }
    delay(20);
    for (uint8_t i = 0; i < S7_ALIAS_COUNT; i++) {
        if (!_writeString(_s7_table[i].eprom_address, _s7_vars[i])) return false;
        delay(5);
    }
    loadService7();
    return true;
}

bool Greenhouse::setValueS7(uint8_t pid, String value) {
    if (pid > S7_ALIAS_COUNT) return false;
    _s7_vars[pid] = value; return true;
}

String Greenhouse::getValueS7(uint8_t pid) const {
    return (pid < S7_ALIAS_COUNT) ? _s7_vars[pid] : "";
}

bool Greenhouse::setValueS7ByName(const char* name, String value) {
    uint8_t pid = findPidByAlias(S7_ALIASES, S7_ALIAS_COUNT, name);
    if (pid == 0xFF) { Serial.printf("[GH] Alias nao encontrado: %s\n", name); return false; }
    return setValueS7(pid, value);
}

String Greenhouse::getValueS7ByName(const char* name) const {
    uint8_t pid = findPidByAlias(S7_ALIASES, S7_ALIAS_COUNT, name);
    return (pid != 0xFF) ? getValueS7(pid) : "";
}

void Greenhouse::broadcastService7(String dest, SendDataCallback callback) {
    if (!callback) return;
    for (uint8_t i = 0; i < S7_PIDS_COUNT; i++) {
        String dataStr = String(_s7_vars[i]);
        String svcStr = String(7), pidStr = String(i);
        svcStr.toUpperCase();
        pidStr.toUpperCase();
        callback(dest, svcStr, pidStr, dataStr);
        delay(50);
    }
}

void Greenhouse::broadcastService7ByName(String dest, SendDataCallback callback) {
    if (!callback) return;
    for (uint8_t i = 0; i < S7_ALIAS_COUNT; i++) {
        callback(dest, String(0x07, HEX), String(S7_ALIASES[i].name), _s7_vars[i]);
        delay(50);
    }
}

void Greenhouse::debugPrintService7() const {
    Serial.printf("\n[GH%d] === SERVICE 7 (Network) ===\n", _gh_id);
    for (uint8_t i = 0; i < S7_ALIAS_COUNT; i++)
        Serial.printf("  0x%02X | %-18s | '%s'\n", S7_ALIASES[i].pid, S7_ALIASES[i].name, _s7_vars[i].c_str());
}

// ============================================================================
// API UNIFICADA
// ============================================================================
bool Greenhouse::setValue(uint8_t service, uint8_t pid, int value) {
    switch (service) {
        case 0x01: return setValueS1(pid, value);
        case 0x02: return setSensorValue(pid, static_cast<float>(value));
        case 0x03: return setStatusValue(pid, value != 0);
        case 0x04: return setActuatorValue(pid, value != 0, false);
        case 0x05: return setValueS5(pid, value);
        case 0x07: return false;
        default:   return false;
    }
}

int Greenhouse::getValue(uint8_t service, uint8_t pid) const {
    switch (service) {
        case 0x01: return getValueS1(pid);
        case 0x02: return static_cast<int>(getSensorValue(pid));
        case 0x03: return getStatusValue(pid) ? 1 : 0;
        case 0x04: return getActuatorValue(pid) ? 1 : 0;
        case 0x05: return getValueS5(pid);
        case 0x07: return 0;
        default:   return 0;
    }
}

bool Greenhouse::setValueByName(uint8_t service, const char* name, int value) {
    switch (service) {
        case 0x01: return setValueS1ByName(name, value);
        case 0x02: return setSensorValueByName(name, static_cast<float>(value));
        case 0x03: return setStatusValueByName(name, value != 0);
        case 0x04: return setActuatorValueByName(name, value != 0, false);
        case 0x05: return setValueS5ByName(name, value);
        default:   return false;
    }
}

int Greenhouse::getValueByName(uint8_t service, const char* name) const {
    switch (service) {
        case 0x01: return getValueS1ByName(name);
        case 0x02: return static_cast<int>(getSensorValueByName(name));
        case 0x03: return getStatusValueByName(name) ? 1 : 0;
        case 0x04: return getActuatorValueByName(name) ? 1 : 0;
        case 0x05: return getValueS5ByName(name);
        default:   return 0;
    }
}

// ============================================================================
// STORAGE INJETAVEL
// ============================================================================
void Greenhouse::setStorage(GreenhouseStorage* storage) {
    storage_ = storage;
}

// Mantido por compatibilidade de API (declarado virtual protected no header).
// A persistencia real acontece dentro dos wrappers _writeValue/_writeBool/_writeString
// chamados pelos setters/saveServiceX. persist() e' no-op.
void Greenhouse::persist(uint16_t /*pid*/, const char* /*value_str*/) {
    // Intencionalmente vazio.
}

void Greenhouse::loadAll() {
    // No STM32 (storage Flash) os loaders leem da Flash via storage_.
    // No ESP32 (storage Null), os loaders sao no-op (retornam defaults).
    loadService1();
    loadService4();
    loadService5();
    loadService7();
}

// ============================================================================
// PROTOCOLO UART — roteamento por service/PID
// ============================================================================
bool Greenhouse::setValueByServicePID(uint8_t service, uint16_t pid,
                                      const char* value_str) {
    if (!value_str) return false;
    if (pid > 0xFF) return false;

    const PidAlias* alias = _getAlias(service, (uint8_t)pid);
    if (!alias) return false;

    switch (service) {
        case 0x01:
            return setValueS1((uint8_t)pid, atoi(value_str));
        case 0x02:
            return setSensorValue((uint8_t)pid, atof(value_str));
        case 0x03:
            return setStatusValue((uint8_t)pid, value_str[0] == '1');
        case 0x04:
            // Atuadores sao safety-critical: persiste imediatamente.
            return setActuatorValue((uint8_t)pid, value_str[0] == '1', true);
        case 0x05:
            return setValueS5((uint8_t)pid, atoi(value_str));
        case 0x07:
            return setValueS7((uint8_t)pid, String(value_str));
        default:
            return false;
    }
}

bool Greenhouse::getValueByServicePID(uint8_t service, uint16_t pid,
                                      char* out, size_t out_len) const {
    if (!out || out_len == 0) return false;
    if (pid > 0xFF) return false;

    const PidAlias* alias = _getAlias(service, (uint8_t)pid);
    if (!alias) return false;

    switch (service) {
        case 0x01:
            snprintf(out, out_len, "%d", getValueS1((uint8_t)pid));
            return true;
        case 0x02:
            snprintf(out, out_len, "%.2f", getSensorValue((uint8_t)pid));
            return true;
        case 0x03:
            snprintf(out, out_len, "%d", getStatusValue((uint8_t)pid) ? 1 : 0);
            return true;
        case 0x04:
            snprintf(out, out_len, "%d", getActuatorValue((uint8_t)pid) ? 1 : 0);
            return true;
        case 0x05:
            snprintf(out, out_len, "%d", getValueS5((uint8_t)pid));
            return true;
        case 0x07:
            snprintf(out, out_len, "%s", getValueS7((uint8_t)pid).c_str());
            return true;
        default:
            return false;
    }
}