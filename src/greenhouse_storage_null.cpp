#include "greenhouse_storage_null.h"

bool GreenhouseStorageNull::writeShort(uint32_t, int16_t)   { return true; }
bool GreenhouseStorageNull::writeByte(uint32_t, uint8_t)    { return true; }
bool GreenhouseStorageNull::writeString(uint32_t, const String&) { return true; }
bool GreenhouseStorageNull::eraseSector(uint32_t)           { return true; }

int16_t GreenhouseStorageNull::readShort(uint32_t)          { return 0; }
uint8_t GreenhouseStorageNull::readByte(uint32_t)           { return 0; }
String  GreenhouseStorageNull::readString(uint32_t)         { return ""; }

GreenhouseStorageNull storage_null;