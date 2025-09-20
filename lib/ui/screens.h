#ifndef EEZ_LVGL_UI_SCREENS_H
#define EEZ_LVGL_UI_SCREENS_H

#include <lvgl.h>

#ifdef __cplusplus
extern "C"
{
#endif

    typedef struct _objects_t
    {
        lv_obj_t *main;
        lv_obj_t *tabmenu;
        lv_obj_t *adctab;
        lv_obj_t *adc33val;
        lv_obj_t *adc33meter;
        lv_obj_t *pwmtab;
        lv_obj_t *btnmatrix;
        lv_obj_t *pwmin;
        lv_obj_t *ledst;
    } objects_t;

    extern objects_t objects;
    extern lv_meter_indicator_t *indicator1;

    enum ScreensEnum
    {
        SCREEN_ID_MAIN = 1,
    };

    void create_screen_main();
    void tick_screen_main();

    void tick_screen_by_id(enum ScreensEnum screenId);
    void tick_screen(int screen_index);

    void create_screens();

#ifdef __cplusplus
}
#endif

#endif /*EEZ_LVGL_UI_SCREENS_H*/