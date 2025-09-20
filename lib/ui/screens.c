#include <string.h>

#include "screens.h"
#include "images.h"
#include "fonts.h"
#include "actions.h"
#include "vars.h"
#include "styles.h"
#include "ui.h"

#include <string.h>

objects_t objects;
lv_obj_t *tick_value_change_obj;
uint32_t active_theme_index = 0;

lv_meter_scale_t * scale0;
lv_meter_indicator_t * indicator1;

void create_screen_main() {
    lv_obj_t *obj = lv_obj_create(0);
    objects.main = obj;
    lv_obj_set_pos(obj, 0, 0);
    lv_obj_set_size(obj, 320, 240);
    {
        lv_obj_t *parent_obj = obj;
        {
            // tabmenu
            lv_obj_t *obj = lv_tabview_create(parent_obj, LV_DIR_TOP, 32);
            objects.tabmenu = obj;
            lv_obj_set_pos(obj, 0, 0);
            lv_obj_set_size(obj, 320, 240);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // adctab
                    lv_obj_t *obj = lv_tabview_add_tab(parent_obj, "ADC Meter");
                    objects.adctab = obj;
                    {
                        lv_obj_t *parent_obj = obj;
                        {
                            // adc33val
                            lv_obj_t *obj = lv_label_create(parent_obj);
                            objects.adc33val = obj;
                            lv_obj_set_pos(obj, 208, 25);
                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                            lv_label_set_text(obj, "0");
                        }
                        {
                            // adc33meter
                            lv_obj_t *obj = lv_meter_create(parent_obj);
                            objects.adc33meter = obj;
                            lv_obj_set_pos(obj, 3, 1);
                            lv_obj_set_size(obj, 180, 180);
                            {
                                lv_meter_scale_t *scale = lv_meter_add_scale(obj);
                                scale0 = scale;
                                lv_meter_set_scale_ticks(obj, scale, 41, 1, 5, lv_color_hex(0xffa0a0a0));
                                lv_meter_set_scale_major_ticks(obj, scale, 10, 3, 10, lv_color_hex(0xffff00f8), 10);
                                lv_meter_set_scale_range(obj, scale, 0, 4095, 300, 120);
                                {
                                    lv_meter_indicator_t *indicator = lv_meter_add_needle_line(obj, scale, 3, lv_color_hex(0xffff0000), -28);
                                    indicator1 = indicator;
                                    lv_meter_set_indicator_value(obj, indicator, 0);
                                }
                            }
                        }
                        {
                            lv_obj_t *obj = lv_label_create(parent_obj);
                            lv_obj_set_pos(obj, 208, 1);
                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                            lv_label_set_text(obj, "ADC33");
                        }
                    }
                }
                {
                    // pwmtab
                    lv_obj_t *obj = lv_tabview_add_tab(parent_obj, "PWM Control");
                    objects.pwmtab = obj;
                    {
                        lv_obj_t *parent_obj = obj;
                        {
                            // btnmatrix
                            lv_obj_t *obj = lv_btnmatrix_create(parent_obj);
                            objects.btnmatrix = obj;
                            lv_obj_set_pos(obj, 0, 41);
                            lv_obj_set_size(obj, 294, 140);
                            static const char *map[16] = {
                                "1",
                                "2",
                                "3",
                                "4",
                                "5",
                                "\n",
                                "6",
                                "7",
                                "8",
                                "9",
                                "0",
                                "\n",
                                "Gen.",
                                "Stop",
                                "DEL",
                                NULL,
                            };
                            lv_btnmatrix_set_map(obj, map);
                            lv_obj_set_style_bg_color(obj, lv_color_hex(0xfff100ff), LV_PART_ITEMS | LV_STATE_DEFAULT);
                            lv_obj_set_style_bg_color(obj, lv_color_hex(0xff900098), LV_PART_ITEMS | LV_STATE_PRESSED);
                        }
                        {
                            // pwmin
                            lv_obj_t *obj = lv_textarea_create(parent_obj);
                            objects.pwmin = obj;
                            lv_obj_set_pos(obj, 0, -1);
                            lv_obj_set_size(obj, 246, 36);
                            lv_textarea_set_max_length(obj, 128);
                            lv_textarea_set_one_line(obj, true);
                            lv_textarea_set_password_mode(obj, false);
                        }
                        {
                            // ledst
                            lv_obj_t *obj = lv_led_create(parent_obj);
                            objects.ledst = obj;
                            lv_obj_set_pos(obj, 262, 1);
                            lv_obj_set_size(obj, 32, 32);
                            lv_led_set_color(obj, lv_color_hex(0xffec4bfd));
                            lv_led_set_brightness(obj, 0);
                        }
                    }
                }
            }
        }
    }
    
    tick_screen_main();
}

void tick_screen_main() {
}



typedef void (*tick_screen_func_t)();
tick_screen_func_t tick_screen_funcs[] = {
    tick_screen_main,
};
void tick_screen(int screen_index) {
    tick_screen_funcs[screen_index]();
}
void tick_screen_by_id(enum ScreensEnum screenId) {
    tick_screen_funcs[screenId - 1]();
}

void create_screens() {
    lv_disp_t *dispp = lv_disp_get_default();
    lv_theme_t *theme = lv_theme_default_init(dispp, lv_palette_main(LV_PALETTE_BLUE), lv_palette_main(LV_PALETTE_RED), true, LV_FONT_DEFAULT);
    lv_disp_set_theme(dispp, theme);
    
    create_screen_main();
}
