#ifndef GREENHOUSE_STORAGE_H
#define GREENHOUSE_STORAGE_H

#include <stdint.h>
#include <stddef.h>

class GreenhouseStorage {
public:
    virtual ~GreenhouseStorage() = default;
    virtual bool save(uint16_t pid, const char* value_str) = 0;
    virtual bool load(uint16_t pid, char* out, size_t out_len) = 0;
    virtual bool erase(uint16_t pid) = 0;
};

#endif // GREENHOUSE_STORAGE_H