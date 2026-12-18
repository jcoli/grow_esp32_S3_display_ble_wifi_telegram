#include "display.h"

// Externs de conexão (definidas no main.cpp / comm_wifi / comm_bt)
extern bool wifi_connected;
extern bool bt_connected;
extern bool ha_connected;

// ============================================================
// VARIÁVEIS INTERNAS DO DISPLAY
// ============================================================
LGFX Display::tft;
static bool initialized = false;

// Buffer do LVGL (alocado dinamicamente na PSRAM)
static lv_color_t *lvgl_buf = nullptr;
static lv_disp_draw_buf_t draw_buf;

// Variáveis de navegação e timers
static lv_timer_t* auto_switch_timer = NULL;
static int current_screen_index = 0; 
static const int TOTAL_SCREENS = 3;
static const uint32_t AUTO_SWITCH_INTERVAL = 10000;

// ============================================================
// FUNÇÃO DE FLUSH (Otimizada para LovyanGFX + DMA no S3)
// ============================================================
static void my_disp_flush(lv_disp_drv_t *disp, const lv_area_t *area, lv_color_t *color_p) {
    uint32_t w = (area->x2 - area->x1 + 1);
    uint32_t h = (area->y2 - area->y1 + 1);

    Display::tft.pushImage(area->x1, area->y1, w, h, (uint16_t*)&color_p->full);
    lv_disp_flush_ready(disp);
}

// ============================================================
// FUNÇÃO AUXILIAR PARA CARREGAR TELAS (EEZ Objects)
// ============================================================
static void carregar_tela_por_indice(int index) {
    lv_obj_t *tela_alvo = nullptr;
    
    switch(index) {
        case 0: 
            tela_alvo = objects.first_screen; 
            lv_scr_load_anim(tela_alvo, LV_SCR_LOAD_ANIM_FADE_ON, 200, 0, false);
            // delay(250);
            tick_screen_first_screen();
            break;
        case 1: 
            tela_alvo = objects.state_screen; 
            lv_scr_load_anim(tela_alvo, LV_SCR_LOAD_ANIM_FADE_ON, 200, 0, false);
            // delay(250);
            tick_screen_state_screen();
            break;
        case 2: 
            tela_alvo = objects.settings_screen;
            lv_scr_load_anim(tela_alvo, LV_SCR_LOAD_ANIM_FADE_ON, 200, 0, false);
            // delay(250);
            tick_screen_settings_screen();
            break;
        default: 
            tela_alvo = objects.first_screen; 
            break;
    }
}

// ============================================================
// CALLBACKS DOS TIMERS
// ============================================================
static void splash_timer_cb(lv_timer_t* timer) {
    current_screen_index = 0;
    carregar_tela_por_indice(0);
    lv_timer_del(timer);
    Serial.println("[DISPLAY] Splash finalizada, indo para Main");
}

static void auto_switch_timer_cb(lv_timer_t* timer) {
    current_screen_index = (current_screen_index + 1) % TOTAL_SCREENS;
    carregar_tela_por_indice(current_screen_index);
}

// ============================================================
// INICIALIZAÇÃO
// ============================================================
void Display::begin() {
    Serial.println("[DISPLAY] Iniciando ST7735 com LovyanGFX...");
    
    if (!tft.init()) {
        Serial.println("❌ Falha ao inicializar o hardware do display.");
        initialized = false;
        return;
    }
    
    tft.setRotation(1);
    tft.fillScreen(TFT_BLACK);
    tft.startWrite();
    tft.endWrite();
    delay(100); 
    
    lv_init();
    
    size_t buffer_size = DISP_HOR_RES * DISP_VER_RES * sizeof(lv_color_t);
    lvgl_buf = (lv_color_t *)heap_caps_malloc(buffer_size, MALLOC_CAP_SPIRAM);
    
    if (lvgl_buf) {
        Serial.printf("✅ Buffer LVGL alocado na PSRAM: %u bytes\n", buffer_size);
    } else {
        Serial.println("⚠️ Falha ao alocar na PSRAM! Usando SRAM interna.");
        lvgl_buf = (lv_color_t *)malloc(buffer_size);
    }

    lv_disp_draw_buf_init(&draw_buf, lvgl_buf, nullptr, buffer_size / sizeof(lv_color_t));

    static lv_disp_drv_t disp_drv;
    lv_disp_drv_init(&disp_drv);
    disp_drv.hor_res = DISP_HOR_RES;
    disp_drv.ver_res = DISP_VER_RES;
    disp_drv.flush_cb = my_disp_flush;
    disp_drv.draw_buf = &draw_buf;
    lv_disp_drv_register(&disp_drv);
    
    ui_init();
    
    if (objects.splash_screen) {
        lv_scr_load_anim(objects.splash_screen, LV_SCR_LOAD_ANIM_NONE, 0, 0, false);
    }
    
    // lv_timer_t* splash_timer = lv_timer_create(splash_timer_cb, 3000, NULL);
    Serial.println("✅ Display::begin splash_timer");
    // lv_timer_set_repeat_count(splash_timer, 1);
    Serial.println("✅ Display::begin splash_timer 1");
    
    auto_switch_timer = lv_timer_create(auto_switch_timer_cb, AUTO_SWITCH_INTERVAL, NULL);
    Serial.println("✅ Display::begin splash_timer 2");
    
    initialized = true;
    Serial.println("✅ Setup completo: Display + LVGL + EEZ-UI!");
}

// ============================================================
// ATUALIZAÇÃO (CHAMAR NO LOOP)
// ============================================================
void Display::update() {
    if (!initialized) return;
    
    updateGreenhouseData(); // Agora lê do gh diretamente
    ui_tick();          
    eez::flow::tick();  
    lv_timer_handler(); 
}

// ============================================================
// GERENCIAMENTO DE TELAS
// ============================================================
void Display::showScreen(ScreenID id) {
    if (id >= SCREEN_COUNT) return;
    current_screen_index = id;
    
    if (auto_switch_timer) {
        lv_timer_reset(auto_switch_timer);
    }
    
    carregar_tela_por_indice(current_screen_index);
}

ScreenID Display::getCurrentScreen() {
    return (ScreenID)current_screen_index;
}

void Display::nextScreen() {
    showScreen((ScreenID)((current_screen_index + 1) % SCREEN_COUNT));
}

void Display::previousScreen() {
    showScreen((ScreenID)((current_screen_index - 1 + SCREEN_COUNT) % SCREEN_COUNT));
}

// ============================================================
// ATUALIZAÇÃO DE DADOS (LÊ DIRETO DO SINGLE SOURCE OF TRUTH)
// ============================================================
void Display::updateGreenhouseData() {
    static char fmt[16];
    static char tbuf[8];

    // =========================================================================
    // SENSORES (Service 2)
    // =========================================================================
    snprintf(fmt, sizeof(fmt), "%.1f", gh.getSensorValue(0));  set_var_temp_int(fmt);
    snprintf(fmt, sizeof(fmt), "%.1f", gh.getSensorValue(1));  set_var_temp_ext(fmt);
    snprintf(fmt, sizeof(fmt), "%.1f", gh.getSensorValue(2));  set_var_hum_int(fmt);
    snprintf(fmt, sizeof(fmt), "%.1f", gh.getSensorValue(3));  set_var_hum_ext(fmt);
    snprintf(fmt, sizeof(fmt), "%.2f", gh.getSensorValue(4));  set_var_vpd(fmt);

    // =========================================================================
    // HORA / DATA — do RTC do ESP32 (nao do gh)
    // =========================================================================
    time_t now = time(nullptr);
    struct tm* t = localtime(&now);
    snprintf(tbuf, sizeof(tbuf), "%02d:%02d", t->tm_hour, t->tm_min);
    set_var_time(tbuf);
    snprintf(tbuf, sizeof(tbuf), "%02d/%02d", t->tm_mday, t->tm_mon + 1);
    set_var_date(tbuf);

    // =========================================================================
    // LEVELS (Service 3)
    // =========================================================================
    set_var_level_irrig_l(gh.getStatusValue(0x00));    // level_irrig_l
    set_var_level_irrig_ll(gh.getStatusValue(0x01));   // level_irrig_ll
    set_var_level_hum_l(gh.getStatusValue(0x02));      // level_hum_l

    // =========================================================================
    // ATUADORES (Service 4) — PID canonico do STM32
    // =========================================================================
    set_var_fan1_inf_on(gh.getActuatorValue(0x00));    // fan1_on
    set_var_fan2_inf_on(gh.getActuatorValue(0x01));    // fan2_on
    set_var_fan3_inf_on(gh.getActuatorValue(0x02));    // fan3_on
    set_var_light1_on(gh.getActuatorValue(0x03));      // light_on
    set_var_relay_1_on(gh.getActuatorValue(0x09));     // relay_1_on
    set_var_relay_2_on(gh.getActuatorValue(0x0A));     // relay_2_on
    set_var_relay_3_on(gh.getActuatorValue(0x0B));     // relay_3_on
    set_var_relay_4_on(gh.getActuatorValue(0x0C));     // relay_4_on

    // =========================================================================
    // PWM (Service 5)
    // =========================================================================
    snprintf(fmt, sizeof(fmt), "%.0f", (float)gh.getValueS5(0)); set_var_fan1_pwm_str(fmt);
    snprintf(fmt, sizeof(fmt), "%.0f", (float)gh.getValueS5(1)); set_var_fan2_pwm_str(fmt);
    snprintf(fmt, sizeof(fmt), "%.0f", (float)gh.getValueS5(2)); set_var_fan3_pwm_str(fmt);
    snprintf(fmt, sizeof(fmt), "%.0f", (float)gh.getValueS5(3)); set_var_light_pwm_str(fmt);

    // =========================================================================
    // HORARIOS AGENDADOS — Service 1 (pares hora/min, formatados HH:MM)
    // =========================================================================
    snprintf(fmt, sizeof(fmt), "%02d:%02d", gh.getValueS1(0x06), gh.getValueS1(0x07)); set_var_light_on_time_str(fmt);
    snprintf(fmt, sizeof(fmt), "%02d:%02d", gh.getValueS1(0x08), gh.getValueS1(0x09)); set_var_light_off_time_str(fmt);
    snprintf(fmt, sizeof(fmt), "%02d:%02d", gh.getValueS1(0x10), gh.getValueS1(0x11)); set_var_irr_1_time_str(fmt);
    snprintf(fmt, sizeof(fmt), "%02d:%02d", gh.getValueS1(0x12), gh.getValueS1(0x13)); set_var_irr_2_time_str(fmt);

    // =========================================================================
    // PWM light/dark — setpoints S1 (fan1_pwm_light_stp = 0x18, fan1_pwm_stp = 0x15)
    // Confirmar se o mapeamento e' esse mesmo ou se a UI espera S5 (PWM atual).
    // =========================================================================
    snprintf(fmt, sizeof(fmt), "%d", gh.getValueS1(0x18)); set_var_fan_pwm_light_str(fmt);
    snprintf(fmt, sizeof(fmt), "%d", gh.getValueS1(0x15)); set_var_fan_pwm_dark_str(fmt);
}


bool Display::isInitialized() {
    return initialized;
}