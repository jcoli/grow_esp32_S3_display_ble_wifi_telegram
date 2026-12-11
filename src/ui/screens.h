#ifndef EEZ_LVGL_UI_SCREENS_H
#define EEZ_LVGL_UI_SCREENS_H

#include <lvgl.h>

#ifdef __cplusplus
extern "C" {
#endif

// Screens

enum ScreensEnum {
    _SCREEN_ID_FIRST = 1,
    SCREEN_ID_SPLASH_SCREEN = 1,
    SCREEN_ID_FIRST_SCREEN = 2,
    SCREEN_ID_STATE_SCREEN = 3,
    SCREEN_ID_SETTINGS_SCREEN = 4,
    _SCREEN_ID_LAST = 4
};

typedef struct _objects_t {
    lv_obj_t *splash_screen;
    lv_obj_t *first_screen;
    lv_obj_t *state_screen;
    lv_obj_t *settings_screen;
    lv_obj_t *img_1;
    lv_obj_t *obj0;
    lv_obj_t *wifi_red;
    lv_obj_t *bt_red;
    lv_obj_t *wifi_green;
    lv_obj_t *bt_green;
    lv_obj_t *home_green;
    lv_obj_t *obj1;
    lv_obj_t *obj2;
    lv_obj_t *obj3;
    lv_obj_t *obj4;
    lv_obj_t *obj5;
    lv_obj_t *obj6;
    lv_obj_t *obj7;
    lv_obj_t *obj8;
    lv_obj_t *obj9;
    lv_obj_t *wifi_green_1;
    lv_obj_t *bt_green_1;
    lv_obj_t *home_green_1;
    lv_obj_t *wifi_red_1;
    lv_obj_t *bt_red_1;
    lv_obj_t *obj10;
    lv_obj_t *obj11;
    lv_obj_t *obj12;
    lv_obj_t *obj13;
    lv_obj_t *obj14;
    lv_obj_t *obj15;
    lv_obj_t *obj16;
    lv_obj_t *obj17;
    lv_obj_t *obj18;
    lv_obj_t *obj19;
    lv_obj_t *obj20;
    lv_obj_t *obj21;
    lv_obj_t *obj22;
    lv_obj_t *obj23;
    lv_obj_t *obj24;
    lv_obj_t *obj25;
    lv_obj_t *obj26;
    lv_obj_t *obj27;
    lv_obj_t *obj28;
    lv_obj_t *obj29;
    lv_obj_t *obj30;
    lv_obj_t *obj31;
    lv_obj_t *obj32;
    lv_obj_t *wifi_red_2;
    lv_obj_t *wifi_green_2;
    lv_obj_t *bt_red_2;
    lv_obj_t *bt_green_2;
    lv_obj_t *home_green_2;
    lv_obj_t *obj33;
    lv_obj_t *obj34;
    lv_obj_t *obj35;
    lv_obj_t *obj36;
    lv_obj_t *obj37;
    lv_obj_t *obj38;
    lv_obj_t *obj39;
    lv_obj_t *obj40;
    lv_obj_t *obj41;
} objects_t;

extern objects_t objects;

void create_screen_splash_screen();
void tick_screen_splash_screen();

void create_screen_first_screen();
void tick_screen_first_screen();

void create_screen_state_screen();
void tick_screen_state_screen();

void create_screen_settings_screen();
void tick_screen_settings_screen();

void tick_screen_by_id(enum ScreensEnum screenId);
void tick_screen(int screen_index);

void create_screens();

#ifdef __cplusplus
}
#endif

#endif /*EEZ_LVGL_UI_SCREENS_H*/