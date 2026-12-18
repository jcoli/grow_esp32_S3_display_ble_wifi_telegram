// src/esp32_command_dispatcher.cpp
#include "esp32_command_dispatcher.h"
#include "uart_protocol.h"
#include "display.h"
#include <stdio.h>

// Referencias externas (declaradas no display.h / comm_bt.h, ver nota no fim)

extern void bleActivity();

static void setup_rtc_from_value(const char* value) {
    int year, month, day, hour, minute, second;
    if (sscanf(value, "%d,%d,%d,%d,%d,%d",
               &year, &month, &day, &hour, &minute, &second) != 6) {
        Serial.printf("[s9] setup_rtc: bad value '%s'\n", value);
        return;
    }

    // Se ja temos hora valida (NTP sincronizou em algum momento), ignora:
    // o relogio do ESP32 e' mais preciso que o RTC do STM32.
    time_t now = time(nullptr);
    if (now > 1700000000) return;   // > Nov/2023

    struct tm tm_rtc = {0};
    tm_rtc.tm_year = year - 1900;
    tm_rtc.tm_mon  = month - 1;
    tm_rtc.tm_mday = day;
    tm_rtc.tm_hour = hour;
    tm_rtc.tm_min  = minute;
    tm_rtc.tm_sec  = second;

    time_t t = mktime(&tm_rtc);
    if (t <= 0) return;

    struct timeval tv = { .tv_sec = t, .tv_usec = 0 };
    settimeofday(&tv, nullptr);
    Serial.printf("[s9] RTC fallback do STM32: %04d-%02d-%02d %02d:%02d:%02d\n",
                  year, month, day, hour, minute, second);
}

void esp32_command_dispatcher(uint8_t service, uint16_t pid, const char* value) {
    if (service != 0x09) return;   // so S9

    switch (pid) {
        case 0x02:
        case 0x09:
            setup_rtc_from_value(value);
            break;
        case 0x03:
            bleActivity();
            break;
        default:
            break;
    }
}