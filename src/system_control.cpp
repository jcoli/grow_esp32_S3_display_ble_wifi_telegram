// src/system_control.cpp
#include "system_control.h"   // puxa Arduino + uart_protocol + greenhouse_instance + comm_wifi + comm_bt + mqtt_control
#include <stdio.h>

static void on_uart_rx(uint8_t service, int32_t pid, const char* value) {
    // 1. Repassa tudo para o BLE se estiver conectado
    if (bt_connected) {
        char buf[128];
        uint8_t device = 1;
        snprintf(buf, sizeof(buf), "%d,%d,%ld,%s, #", device, service, pid, value);
        forwardToBLE(buf);
    }

    // 2. Service 6: controle de módulos
    //    pid 0 = WiFi | pid 1 = BLE | pid 2 = HA/MQTT
    //    value 1 = habilitar + init | value 0 = desabilitar
    if (service == 6) {
        bool enable = (atoi(value) != 0);

        switch (pid) {
            case 0: { // WiFi
                bool was = wifi_enabled;
                wifi_enabled = enable;
                if (enable && !was) {
                    initWiFi();          // initWiFi() já checa wifi_enabled
                } else if (!enable && was) {
                    if (wifi_connected) {
                        WiFi.disconnect(true);   // true = radio off
                    }
                    wifi_connected = false;
                }
                break;
            }

            case 1: { // BLE
                bool was = bt_enabled;
                bt_enabled = enable;
                if (enable && !was) {
                    initBLE();           // initBLE() já checa bt_enabled
                } else if (!enable && was) {
                    if (bt_connected || bt_enabled) {
                        NimBLEDevice::deinit(true);
                    }
                    bt_connected = false;
                }
                break;
            }

            case 2: { // Home Assistant / MQTT
                bool was = ha_enabled;
                ha_enabled = enable;
                if (enable && !was) {
                    mqtt_begin();        // mqtt_begin() já checa ha_enabled
                } else if (!enable && was) {
                    // mqtt_stop();         // disconnect + zera flags
                }
                break;
            }
        }
    }
}

void system_control_init() {
    // uart_set_rx_callback(on_uart_rx);
}