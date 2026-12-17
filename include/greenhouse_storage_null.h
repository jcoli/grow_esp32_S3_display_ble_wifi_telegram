#ifndef GREENHOUSE_STORAGE_NULL_H
#define GREENHOUSE_STORAGE_NULL_H

#include <Arduino.h>
#include "greenhouse_storage.h"

// Backend ESP32: no-op. RAM-Only, a verdade mora no STM32.
class GreenhouseStorageNull : public GreenhouseStorage {
public:
    bool writeShort(uint32_t addr, int16_t value) override;
    bool writeByte(uint32_t addr, uint8_t value) override;
    bool writeString(uint32_t addr, const String& value) override;
    bool eraseSector(uint32_t addr) override;

    int16_t readShort(uint32_t addr) override;
    uint8_t readByte(uint32_t addr) override;
    String  readString(uint32_t addr) override;
};

extern GreenhouseStorageNull storage_null;

#endif // GREENHOUSE_STORAGE_NULL_H