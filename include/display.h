#ifndef DISPLAY_H
#define DISPLAY_H

#include <Arduino.h>
#include <LovyanGFX.hpp> // <-- MUDANÇA: LovyanGFX no lugar de TFT_eSPI
#include <lvgl.h>

// Headers do EEZ UI
#include "ui/ui.h"
#include "ui/vars.h"
#include "ui/screens.h"
#include "tools.h"
#include <cstdio>    // Para snprintf
#include "variables.h"


// ============================================================
// DADOS COMPARTILHADOS DA ESTUFA (para o Display)
// ============================================================
struct GreenhouseData {
    float temp_int_eez;
    float hum_int_eez;
    float temp_ext_eez;
    float hum_ext_eez;
    float vpd_eez;
    float fan1_pwm_eez;
    float fan2_pwm_eez;
    float fan3_pwm_eez;
    float light_pwm_eez;
    bool fan1_on_eez;
    bool fan2_on_eez;
    bool fan3_on_eez;
    bool light_on_eez;
    bool relay1_on_eez;
    bool relay2_on_eez;
    bool relay3_on_eez;
    bool relay4_on_eez;
    bool relay5_on_eez;
    bool relay6_on_eez;
    bool hum1_on_eez;
    bool dehum1_on_eez;
    bool pump1_on_eez;
    bool pump2_on_eez;
    bool pump3_on_eez;
    bool level_irrig_l_eez;
    bool level_irrig_ll_eez;
    bool level_hum_ll_eez;
    int light_hr_on_eez;
    int light_min_on_eez;
    int light_hr_off_eez;
    int light_min_off_eez;

    int irr_1_hr_stp_eez;
    int irr_1_min_stp_eez;
    int irr_2_hr_stp_eez;
    int irr_2_min_stp_eez;

    int relay1_hr_on_eez;
    int relay1_min_on_eez;
    int relay1_hr_off_eez;
    int relay1_min_off_eez;
    unsigned long datetime_eez;
    uint8_t datetime_day_eez;      // 1-31
    uint8_t datetime_month_eez;    // 1-12
    uint8_t datetime_year_eez;     // 0-59
    uint8_t datetime_hour_eez;     // 0-23
    uint8_t datetime_minute_eez;   // 0-59
    int fan1_inf_pwm_stp_eez;
    int fan1_inf_pwm_light_stp_eez;
};

// Variável global que armazena o estado atual (definida em main.cpp)
extern GreenhouseData current_data;

// ============================================================
// STATUS DE CONECTIVIDADE
// ============================================================
struct ConnectivityStatus {
    bool wifi_connected;
    String wifi_ssid;
    int wifi_rssi;
    bool bt_connected;
    bool mqtt_connected;
    String mqtt_status;
    unsigned long last_ntp_sync;
};

// ============================================================
// DEFINIÇÕES DO DISPLAY
// ============================================================
#define DISP_HOR_RES 160
#define DISP_VER_RES 128

enum ScreenID {
    SCREEN_MAIN = 0,
    SCREEN_STATUS = 1,
    SCREEN_SETTINGS = 2,
    SCREEN_COUNT
};

// ============================================================
// CLASSE LOVYANGFX CONFIGURADA PARA ST7735 + HSPI
// ============================================================
class LGFX : public lgfx::LGFX_Device {
  lgfx::Panel_ST7735S _panel_instance;
  lgfx::Bus_SPI       _bus_instance;
  lgfx::Light_PWM     _light_instance;

public:
  LGFX(void) {
    // 1. Barramento SPI (HSPI)
    {
      auto cfg = _bus_instance.config();
      cfg.spi_host = SPI2_HOST; // HSPI no ESP32-S3
      cfg.spi_mode = 0;
      cfg.freq_write = 20000000;
      cfg.freq_read  = 16000000;
      cfg.spi_3wire  = false;
      cfg.use_lock   = true;
      cfg.dma_channel = SPI_DMA_CH_AUTO;
      
      cfg.pin_sclk = 12;
      cfg.pin_mosi = 11;
      cfg.pin_miso = 13;
      cfg.pin_dc   = 4;
      
      _bus_instance.config(cfg);
      _panel_instance.setBus(&_bus_instance);
    }

    // 2. Painel
    {
      auto cfg = _panel_instance.config();
      cfg.pin_cs   = 10;
      cfg.pin_rst  = 5;
      cfg.pin_busy = -1;
      
      cfg.memory_width  = 132;
      cfg.memory_height = 162;
      cfg.panel_width   = 128;
      cfg.panel_height  = 160;
      
      cfg.offset_x = 1;
      cfg.offset_y = 2;
      cfg.offset_rotation = 0;
      
      cfg.dummy_read_pixel = 8;
      cfg.dummy_read_bits  = 1;
      cfg.readable         = false;
      cfg.invert           = false;
      cfg.rgb_order        = true; // <-- TRUE para corrigir as cores no LovyanGFX
      cfg.dlen_16bit       = false;
      cfg.bus_shared       = true;
      
      _panel_instance.config(cfg);
    }

    // 3. Backlight
    {
      auto cfg = _light_instance.config();
      cfg.pin_bl = 15;
      cfg.invert = false;
      cfg.freq   = 44100;
      
      _light_instance.config(cfg);
      _panel_instance.setLight(&_light_instance);
    }

    setPanel(&_panel_instance);
  }
};

// ============================================================
// API PÚBLICA DO MÓDULO DISPLAY
// ============================================================
namespace Display {
    void begin();
    void update();
    
    void showScreen(ScreenID id);
    ScreenID getCurrentScreen();
    void nextScreen();
    void previousScreen();
    
    void updateGreenhouseData(const GreenhouseData& data);
    void updateConnectivityStatus(const ConnectivityStatus& status);
    
    bool isInitialized();
    
    extern LGFX tft; // Instância global do display
}

#endif // DISPLAY_H