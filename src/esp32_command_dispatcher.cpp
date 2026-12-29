#include "esp32_command_dispatcher.h"
#include "uart_protocol.h"
#include <time.h>
#include <sys/time.h>
#include <stdio.h>

extern void initWiFi();
extern void initBLE();
extern bool mqttInit();
extern void bleActivity();

static void setup_rtc_from_value(const char* value) {
    Serial.printf("setup_rtc_from_value");
    int year, month, day, hour, minute, second;
    if (sscanf(value, "%d,%d,%d,%d,%d,%d",
               &year, &month, &day, &hour, &minute, &second) != 6) {
        Serial.printf("[s9] bad value '%s'\n", value);
        return;
    }
    if (year < 100) year += 2000;   // STM32 RTC manda 2 digitos (ex.: 26 → 2026)

    struct tm tm_rtc = {0};
    tm_rtc.tm_year = year - 1900;
    tm_rtc.tm_mon  = month - 1;
    tm_rtc.tm_mday = day;
    tm_rtc.tm_hour = hour;
    tm_rtc.tm_min  = minute;
    tm_rtc.tm_sec  = second;
    tm_rtc.tm_isdst = -1;           // deixa o mktime resolver DST/TZ

    time_t t = mktime(&tm_rtc);
    if (t <= 0) {
        Serial.printf("[s9] mktime failed for %04d-%02d-%02d\n", year, month, day);
        return;
    }

    struct timeval tv = { .tv_sec = t, .tv_usec = 0 };
    settimeofday(&tv, nullptr);
    Serial.printf("[s9] RTC set: %04d-%02d-%02d %02d:%02d:%02d\n",
                  year, month, day, hour, minute, second);
}

void esp32_command_dispatcher(uint8_t service, uint16_t pid, const char* value) {
    

    if (service == 6) {
        Serial.printf("[cmd] svc=%u pid=%u val='%s'\n", service, pid, value);
        switch (pid) {
            case 0: initWiFi();
            case 1: initBLE();
            case 2: mqttInit();
            default: break;
        }
    }    
    if (service == 9) {
        Serial.printf("[cmd] svc=%u pid=%u val='%s'\n", service, pid, value);
        switch (pid) {
            case 2:
            case 9: setup_rtc_from_value(value); break;
            case 3: bleActivity(); break;
            default: break;
        }
    }
}