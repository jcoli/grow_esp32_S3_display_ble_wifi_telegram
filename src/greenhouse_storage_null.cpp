#include "greenhouse_storage.h"

// ESP32 é RAM-Only: não persiste nada. A verdade mora no STM32.
class GreenhouseStorageNull : public GreenhouseStorage {
public:
    bool save(uint16_t, const char*) override { return false; }
    bool load(uint16_t, char*, size_t) override { return false; }
    bool erase(uint16_t) override { return false; }
};

GreenhouseStorageNull storage_null;