#include "uart_protocol.h"


static HardwareSerial UartLink(UART_PORT_NUM);
static char   rxBuf[UART_RX_BUF_SIZE];
static size_t rxLen = 0;
static UartRxCallback rx_callback = nullptr;

static inline bool service_is_float (uint8_t svc) { return svc == 2; }
static inline bool service_is_string(uint8_t svc) { return svc == 7; }

void uart_set_rx_callback(UartRxCallback cb) {
    rx_callback = cb;
}


static void process_line(char* line) {
    // Ignora datetime do STM32 (9,9,9,...) — ESP32 tem RTC próprio
    if (strncmp(line, "9,9,9,", 6) == 0) {
    int yy, mo, dd, hh, mi, ss;
    if (sscanf(line, "9,9,9,%d,%d,%d,%d,%d,%d",
               &yy, &mo, &dd, &hh, &mi, &ss) == 6) {
        // Garante TZ (Brasil UTC-3) — idempotente, caso o WiFi ainda não tenha subido
        setenv("TZ", "UTC3", 1);
        tzset();

        struct tm t;
        memset(&t, 0, sizeof(t));
        t.tm_year  = 100 + yy;   // 2000+yy - 1900  (26 → 126 = 2026)
        t.tm_mon   = mo - 1;     // 0-11
        t.tm_mday  = dd;
        t.tm_hour  = hh;
        t.tm_min   = mi;
        t.tm_sec   = ss;
        t.tm_isdst = -1;

        time_t epoch = mktime(&t);          // interpreta como local (TZ)
        struct timeval tv = { .tv_sec = epoch, .tv_usec = 0 };
        settimeofday(&tv, nullptr);

        // Serial.printf("[RTC] set %04d-%02d-%02d %02d:%02d:%02d (epoch=%ld)\n",
                    //   2000 + yy, mo, dd, hh, mi, ss, (long)epoch);
        }
        return;
    }

    if (strncmp(line, "1,0x09,3,1", 10) == 0) {
        // Recoloca o finalizador que o App Android espera
        strcat(line, ",#"); 
        
        Serial.printf("⚡ LifeBit PONG interceptado e enviado ao BLE: %s\n", line);
        
        // Envia direto para o BLE, bypassando o parser atoi (que falharia com "0x09")
        ble_send_raw_notification(line);
        
        return; 
    }

    // Formato: "<from>,<service>,<pid>,<value>,"
    char* p1 = strchr(line, ',');
    if (!p1) return;
    char* p2 = strchr(p1 + 1, ',');
    if (!p2) return;
    char* p3 = strchr(p2 + 1, ',');
    if (!p3) return;

    *p1 = '\0';
    *p2 = '\0';
    *p3 = '\0';

    const uint8_t service = (uint8_t)atoi(p1 + 1);
    const int32_t pid     = (int32_t)atol(p2 + 1);
    char*         value   = p3 + 1;

    // Limpa vírgula/espaços finais do value ("Rosswel," → "Rosswel")
    int len = strlen(value);
    while (len > 0 && (value[len-1] == ',' || value[len-1] == ' ' ||
                       value[len-1] == '\r' || value[len-1] == '\n')) {
        value[--len] = '\0';
    }

    // Serial.printf("[UART] svc=%u pid=%ld val='%s'\n", service, (long)pid, value);

    if (rx_callback) rx_callback(service, pid, value);

    if (service == 8) {
        gh.setAlarmValue(pid, (int32_t)atol(value));
    } else if (service_is_float(service)) {
        gh.setFloat(service, pid, (float)atof(value));
    } else if (service_is_string(service)) {
        gh.setString(service, pid, value);
    } else {
        gh.setInt(service, pid, (int32_t)atol(value));
    }
}


void uart_protocol_init() {
    UartLink.begin(UART_BAUD, SERIAL_8N1, UART_RX_PIN, UART_TX_PIN);
    rxLen = 0;
}

void uart_protocol_loop() {
    while (UartLink.available() > 0) {
        const char c = (char)UartLink.read();

        if (c == '#') {
            if (rxLen > 0) {
                rxBuf[rxLen] = '\0';
                process_line(rxBuf);
                rxLen = 0;
            }
        }
        else if (c == '\n' || c == '\r') {
            continue;
        }
        else {
            if (rxLen < (UART_RX_BUF_SIZE - 1)) {
                rxBuf[rxLen++] = c;
            } else {
                rxLen = 0;
            }
        }
    }

    if (gh.alarm_acked != 0) {
        uart_send_ack_alarms();
        gh.alarm_acked = 0;
    }
}


void uart_send_int(uint8_t service, int32_t pid, int32_t value) {
    // Serial.println("uart: uart_send_int");
    char buf[UART_TX_BUF_SIZE];
    int n = snprintf(buf, sizeof(buf), "%u,%ld,%ld, #", (unsigned)service, (long)pid, (long)value);
    if (n > 0 && n < (int)sizeof(buf)) UartLink.write((const uint8_t*)buf, (size_t)n);
}

void uart_send_float(uint8_t service, int32_t pid, float value) {
    // Serial.println("uart: uart_send_float");
    char buf[UART_TX_BUF_SIZE];
    int n = snprintf(buf, sizeof(buf), "%u,%ld,%.3f, #", (unsigned)service, (long)pid, (double)value);
    if (n > 0 && n < (int)sizeof(buf)) UartLink.write((const uint8_t*)buf, (size_t)n);
}

void uart_send_string(uint8_t service, int32_t pid, const char* value) {
    // Serial.println("uart: uart_send_string");
    if (!value) return;
    char buf[UART_TX_BUF_SIZE];
    int n = snprintf(buf, sizeof(buf), "%u,%ld,%s, #", (unsigned)service, (long)pid, value);
    if (n > 0 && n < (int)sizeof(buf)) UartLink.write((const uint8_t*)buf, (size_t)n);
}

void uart_send_datetime(const char* datetime_str) {
    // Serial.println("uart: uart_send_datetime");
    if (!datetime_str) return;
    char buf[UART_TX_BUF_SIZE];
    int n = snprintf(buf, sizeof(buf), "9,9,9,%s, #", datetime_str);
    if (n > 0 && n < (int)sizeof(buf)) UartLink.write((const uint8_t*)buf, (size_t)n);
}

void uart_send_ack_alarms() {
    // Serial.println("uart: uart_send_ack_alarms");
    uart_send_int(8, ALARM_PID_ACK_CMD, 1);
}

void uart_send_raw(const char* raw_msg) {
    // Serial.println("uart: uart_send_raw");
    if (!raw_msg) return;
    UartLink.write((const uint8_t*)raw_msg, strlen(raw_msg));
}

