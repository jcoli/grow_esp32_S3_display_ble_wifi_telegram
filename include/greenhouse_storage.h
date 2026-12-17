#ifndef GREENHOUSE_STORAGE_H
#define GREENHOUSE_STORAGE_H

#include <stdint.h>
#include <stddef.h>
#include <Arduino.h>   // Arduino String

// Interface abstrata de persistência. Expõe as MESMAS primitivas do eprom.h,
// para que o Greenhouse não precise saber qual backend está em uso.
//   - STM32: implementação via SPIFlash (eprom.cpp) — comportamento idêntico ao atual.
//   - ESP32: implementação no-op (RAM-Only).
class GreenhouseStorage {
public:
    virtual ~GreenhouseStorage() = default;

    virtual bool writeShort(uint32_t addr, int16_t value) = 0;
    virtual bool writeByte(uint32_t addr, uint8_t value) = 0;
    virtual bool writeString(uint32_t addr, const String& value) = 0;
    virtual bool eraseSector(uint32_t addr) = 0;

    virtual int16_t readShort(uint32_t addr) = 0;
    virtual uint8_t readByte(uint32_t addr) = 0;
    virtual String  readString(uint32_t addr) = 0;
};

#endif // GREENHOUSE_STORAGE_H