#include "event.h"
#include <Arduino.h>

void update_acd33_meter(lv_timer_t *timer)
{
    LV_UNUSED(timer);
    lv_meter_set_indicator_value(objects.adc33meter, indicator1, analogRead(33));
    lv_label_set_text(objects.adc33val, String(analogRead(33)).c_str());
}

void event_btnmatrix(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    lv_obj_t *obj = lv_event_get_target(e);
    if (code == LV_EVENT_VALUE_CHANGED && obj == objects.btnmatrix)
    {
        uint32_t id = lv_btnmatrix_get_selected_btn(obj);
        const char *txt = lv_btnmatrix_get_btn_text(obj, id);
        // lv_textarea_add_text(objects.pwmin, txt);

        if (strcmp(txt, "DEL") == 0)
        {
            lv_textarea_del_char(objects.pwmin);
        }

        else if (strcmp(txt, "GEN.") == 0)
        {
            const char *pwm_str = lv_textarea_get_text(objects.pwmin);
            int pwm_val = atoi(pwm_str);
            analogWrite(26, pwm_val);
            lv_led_on(objects.ledst);
        }

        else if (strcmp(txt, "STOP") == 0)
        {
            analogWrite(26, 0);
        }
    }
}