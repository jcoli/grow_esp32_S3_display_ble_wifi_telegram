#ifndef DISPLAY_H
#define DISPLAY_H

#include <Arduino.h>
#include <LovyanGFX.hpp>
#include <lvgl.h>

// Headers do EEZ UI
#include "ui/ui.h"
#include "ui/vars.h"
#include "ui/screens.h"
#include <cstdio>
#include "greenhouse_instance.h"
#include "uart_protocol.h"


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
      cfg.rgb_order        = true;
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
    
    // Não recebe mais struct! Lê direto do gh.
    void updateGreenhouseData(); 
    
    bool isInitialized();
    
    extern LGFX tft; // Instância global do display
}

#endif // DISPLAY_H