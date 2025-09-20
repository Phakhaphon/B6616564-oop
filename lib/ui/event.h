#ifndef EVENT_H
#define EVENT_H
#include <lvgl.h>
#include "ui.h"
#if defined(EEZ_FOR_LVGL)
#include <eez/flow/lvgl_api.h>
#endif
#if !defined(EEZ_FOR_LVGL)
#include "screens.h"
#endif
#ifdef __cplusplus
extern "C"
{
#endif
    void update_acd33_meter(lv_timer_t *timer);
    void event_btnmatrix(lv_event_t *e);

#ifdef __cplusplus
}
#endif
#endif