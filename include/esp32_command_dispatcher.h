#ifndef ESP32_COMMAND_DISPATCHER_H
#define ESP32_COMMAND_DISPATCHER_H

#include <stdint.h>

void esp32_command_dispatcher(uint8_t service, uint16_t pid, const char* value);

#endif