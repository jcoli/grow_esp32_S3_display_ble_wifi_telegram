#include "display.h"

// ============================================================
// VARIÁVEIS INTERNAS DO DISPLAY
// ============================================================
LGFX Display::tft;
static bool initialized = false;

// Buffer do LVGL (alocado dinamicamente na PSRAM)
static lv_color_t *lvgl_buf = nullptr;
static lv_disp_draw_buf_t draw_buf;

// Variáveis de navegação e timers (trazidos do código antigo)
static lv_timer_t* auto_switch_timer = NULL;
static int current_screen_index = 0; 
static const int TOTAL_SCREENS = 3; // first, state, settings
static const uint32_t AUTO_SWITCH_INTERVAL = 10000; // 10 segundos

// ============================================================
// FUNÇÃO DE FLUSH (Otimizada para LovyanGFX + DMA no S3)
// ============================================================
static void my_disp_flush(lv_disp_drv_t *disp, const lv_area_t *area, lv_color_t *color_p) {
    uint32_t w = (area->x2 - area->x1 + 1);
    uint32_t h = (area->y2 - area->y1 + 1);

    // pushImage da LovyanGFX é nativamente otimizado para DMA no ESP32-S3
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
            delay(250);
            tick_screen_first_screen();
            break;
        case 1: 
            tela_alvo = objects.state_screen; 
            lv_scr_load_anim(tela_alvo, LV_SCR_LOAD_ANIM_FADE_ON, 200, 0, false);
            delay(250);
            tick_screen_state_screen();
            break;
        case 2: 
            tela_alvo = objects.settings_screen;
            lv_scr_load_anim(tela_alvo, LV_SCR_LOAD_ANIM_FADE_ON, 200, 0, false);
            delay(250);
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
    Serial.printf("[DISPLAY] Troca automática para índice: %d\n", current_screen_index);
    carregar_tela_por_indice(current_screen_index);
}

// ============================================================
// INICIALIZAÇÃO
// ============================================================
void Display::begin() {
    Serial.println("[DISPLAY] Iniciando ST7735 com LovyanGFX...");
    
    // 1. Inicializa Hardware (LovyanGFX já cuida do Backlight internamente)
    if (!tft.init()) {
        Serial.println("❌ Falha ao inicializar o hardware do display.");
        initialized = false;
        return;
    }
    
    Serial.println("✅ Display hardware inicializado com SUCESSO!");
    tft.setRotation(1); // Landscape
    tft.fillScreen(TFT_BLACK);
    tft.startWrite(); // Garante que o SPI está configurado
    tft.endWrite();
    delay(100); 
    
    // 2. Inicializa LVGL
    Serial.println("[LVGL] Inicializando...");
    lv_init();
    
    // 3. Aloca buffer na PSRAM (1/4 da altura da tela = 160x30 = 4800 pixels = 9600 bytes)
    size_t buffer_size = DISP_HOR_RES * DISP_VER_RES * sizeof(lv_color_t);
    lvgl_buf = (lv_color_t *)heap_caps_malloc(buffer_size, MALLOC_CAP_SPIRAM);
    
    if (lvgl_buf) {
        Serial.printf("✅ Buffer LVGL alocado na PSRAM: %u bytes\n", buffer_size);
    } else {
        Serial.println("⚠️ Falha ao alocar na PSRAM! Usando SRAM interna (Fallback).");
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
    
    Serial.println("✅ Driver de display LVGL registrado!");

    // 4. Inicializa UI e Flow do EEZ
    Serial.println("[EEZ] Inicializando UI...");
    ui_init();
    
    // Carrega a Splash Screen primeiro
    if (objects.splash_screen) {
        lv_scr_load_anim(objects.splash_screen, LV_SCR_LOAD_ANIM_NONE, 0, 0, false);
    }
    
    // Timer para sair da Splash após 3 segundos e ir para a Main
    lv_timer_t* splash_timer = lv_timer_create(splash_timer_cb, 3000, NULL);
    lv_timer_set_repeat_count(splash_timer, 1); // Executa apenas 1 vez
    
    // Inicia o timer de troca automática entre as telas principais
    auto_switch_timer = lv_timer_create(auto_switch_timer_cb, AUTO_SWITCH_INTERVAL, NULL);
    
    initialized = true;
    Serial.println("✅ Setup completo: Display + LVGL + EEZ-UI!");
}

// ============================================================
// ATUALIZAÇÃO (CHAMAR NO LOOP)
// ============================================================
void Display::update() {
    if (!initialized) return;
    
    // 1. Atualiza as variáveis da UI com os dados mais recentes do sistema
    updateGreenhouseData(current_data);
    
    // 2. Processa o ecossistema EEZ e LVGL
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
        lv_timer_reset(auto_switch_timer); // Reseta o timer após toque manual
    }
    
    carregar_tela_por_indice(current_screen_index);
    Serial.printf("[DISPLAY] Mostrando tela %d\n", current_screen_index);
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
// ATUALIZAÇÃO DE DADOS (MAPEIA STRUCT → VARIÁVEIS NATIVAS EEZ)
// ============================================================
void Display::updateGreenhouseData(const GreenhouseData& data) {
    char fmt[32];

    // 1. Temperaturas e Umidades
    snprintf(fmt, sizeof(fmt), "%.1f", data.temp_int_eez);
    set_var_temp_int(fmt);
    
    snprintf(fmt, sizeof(fmt), "%.1f", data.temp_ext_eez);
    set_var_temp_ext(fmt);
    
    snprintf(fmt, sizeof(fmt), "%.1f", data.hum_int_eez);
    set_var_hum_int(fmt);
    
    snprintf(fmt, sizeof(fmt), "%.1f", data.hum_ext_eez);
    set_var_hum_ext(fmt);
    
    // 2. VPD
    snprintf(fmt, sizeof(fmt), "%.2f", data.vpd_eez);
    set_var_vpd(fmt);
    
    // 3. Data e Hora
    snprintf(fmt, sizeof(fmt), "%02d:%02d", data.datetime_hour_eez, data.datetime_minute_eez);
    set_var_time(fmt);
    
    snprintf(fmt, sizeof(fmt), "%02d/%02d", data.datetime_day_eez, data.datetime_month_eez);
    set_var_date(fmt);

    // 4. Status de Conectividade (Assumindo que são variáveis globais em variables.h)
    
    set_var_wifi_connected(wifi_connected);
    set_var_bt_connected(bt_connected);
    set_var_ha_connected(ha_connected);

    // 5. Alertas de Nível
    set_var_level_irrig_l(data.level_irrig_l_eez);
    set_var_level_irrig_ll(data.level_irrig_ll_eez);
    set_var_level_hum_l(data.level_hum_ll_eez);

    // 6. Atuadores
    set_var_fan1_inf_on(data.fan1_on_eez);
    set_var_fan2_inf_on(data.fan2_on_eez);
    set_var_fan3_inf_on(data.fan3_on_eez);
    set_var_light1_on(data.light_on_eez);
    set_var_relay_1_on(data.relay1_on_eez);
    set_var_relay_2_on(data.relay2_on_eez);
    set_var_relay_3_on(data.relay3_on_eez);
    set_var_relay_4_on(data.relay4_on_eez);

    // 7. PWMs Atuais
    snprintf(fmt, sizeof(fmt), "%.0f", data.fan1_pwm_eez);
    set_var_fan1_pwm_str(fmt);
    
    snprintf(fmt, sizeof(fmt), "%.0f", data.fan2_pwm_eez);
    set_var_fan2_pwm_str(fmt);
    
    snprintf(fmt, sizeof(fmt), "%.0f", data.fan3_pwm_eez);
    set_var_fan3_pwm_str(fmt);

    snprintf(fmt, sizeof(fmt), "%.0f", data.light_pwm_eez);
    set_var_light_pwm_str(fmt);

    // 8. Settings de Horário
    snprintf(fmt, sizeof(fmt), "%02d:%02d", data.light_hr_on_eez, data.light_min_on_eez);
    set_var_light_on_time_str(fmt);

    snprintf(fmt, sizeof(fmt), "%02d:%02d", data.light_hr_off_eez, data.light_min_off_eez);
    set_var_light_off_time_str(fmt);

    snprintf(fmt, sizeof(fmt), "%02d:%02d", data.irr_1_hr_stp_eez, data.irr_1_min_stp_eez);
    set_var_irr_1_time_str(fmt);

    snprintf(fmt, sizeof(fmt), "%02d:%02d", data.irr_2_hr_stp_eez, data.irr_2_min_stp_eez);
    set_var_irr_2_time_str(fmt);

    // 9. PWMs de configuração dos Fans (Settings)
    snprintf(fmt, sizeof(fmt), "%d", data.fan1_inf_pwm_light_stp_eez);
    set_var_fan_pwm_light_str(fmt);

    snprintf(fmt, sizeof(fmt), "%d", data.fan1_inf_pwm_stp_eez);
    set_var_fan_pwm_dark_str(fmt);
}

bool Display::isInitialized() {
    return initialized;
}