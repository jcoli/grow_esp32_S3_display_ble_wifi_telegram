#ifndef LV_CONF_H
#define LV_CONF_H
#include <stdint.h>

/*====================
   CORE SETTINGS
======================*/
#define LV_COLOR_DEPTH 16
#define LV_COLOR_16_SWAP 1  /* <-- MUDE AQUI: 0 para 1 (Corrige as cores no LovyanGFX) */

/*====================
   MEMÓRIA (PSRAM)
======================*/
#define LV_MEM_CUSTOM 1     /* <-- MUDE AQUI: 0 para 1 (Usa a PSRAM de 8MB) */
#if LV_MEM_CUSTOM == 0
    #define LV_MEM_SIZE (32U * 1024U)
#else
    #define LV_MEM_CUSTOM_INCLUDE <stdlib.h>
    #define LV_MEM_CUSTOM_ALLOC   malloc
    #define LV_MEM_CUSTOM_FREE    free
    #define LV_MEM_CUSTOM_REALLOC realloc
#endif

#define LV_TICK_CUSTOM 1
#ifndef LV_LAYOUT_NONE
#define LV_LAYOUT_NONE 0
#endif
#if LV_TICK_CUSTOM
#define LV_TICK_CUSTOM_INCLUDE "Arduino.h"
#define LV_TICK_CUSTOM_SYS_TIME_EXPR (millis())
#endif

/* Desativar animações economiza muita RAM e CPU */
#define LV_USE_ANIMATION 0

/*====================
   FONT SETTINGS
======================*/
/* Fontes personalizadas do EEZ Studio */
#define LV_FONT_CUSTOM_DECLARE \
    LV_FONT_DECLARE(ui_font_mont_serrat) \
    LV_FONT_DECLARE(ui_font_mont_serrat_italic)

#define LV_FONT_MONTSERRAT_8 1
#define LV_FONT_MONTSERRAT_10 1
#define LV_FONT_MONTSERRAT_12 1
#define LV_FONT_MONTSERRAT_14 1
#define LV_FONT_MONTSERRAT_16 1
#define LV_FONT_DEFAULT &lv_font_montserrat_10

// Desative TODAS as outras para liberar memória:
#define LV_FONT_MONTSERRAT_18 0
#define LV_FONT_MONTSERRAT_20 0
#define LV_FONT_MONTSERRAT_22 0
#define LV_FONT_MONTSERRAT_24 0
#define LV_FONT_MONTSERRAT_26 0
#define LV_FONT_MONTSERRAT_28 0
#define LV_FONT_MONTSERRAT_30 0
#define LV_FONT_MONTSERRAT_32 0
#define LV_FONT_MONTSERRAT_34 0
#define LV_FONT_MONTSERRAT_36 0
#define LV_FONT_MONTSERRAT_38 0
#define LV_FONT_MONTSERRAT_40 0
#define LV_FONT_MONTSERRAT_42 0
#define LV_FONT_MONTSERRAT_44 0
#define LV_FONT_MONTSERRAT_46 0
#define LV_FONT_MONTSERRAT_48 0

/*====================
   WIDGETS
======================*/
#define LV_USE_ARC 1
#define LV_USE_BAR 1
#define LV_USE_BTN 1
#define LV_USE_LABEL 1
#define LV_USE_LINE 1
#define LV_USE_IMG 1

/* Dependências internas do LVGL 8 */
#define LV_USE_TEXTAREA 1
#define LV_USE_DROPDOWN 1
#define LV_USE_KEYBOARD 1
#define LV_USE_SPINBOX 1
#define LV_USE_CALENDAR 1
#define LV_USE_CALENDAR_HEADER_DROPDOWN 1

#endif /* LV_CONF_H */