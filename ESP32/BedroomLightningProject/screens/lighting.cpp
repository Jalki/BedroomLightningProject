#include "lighting.h"

#include <lvgl.h>

static lv_obj_t* screen;

static void brightnessChanged(lv_event_t* e)
{
    lv_obj_t* slider =
        lv_event_get_target(e);

    int value =
        lv_slider_get_value(slider);

    // Send to ESP-NOW here
}

namespace Lighting{

    void create()
    {
        screen = lv_obj_create(nullptr);

        lv_obj_t* slider =
            lv_slider_create(screen);

        lv_obj_set_width(slider,300);

        lv_obj_center(slider);

        lv_obj_add_event_cb(
            slider,
            brightnessChanged,
            LV_EVENT_VALUE_CHANGED,
            nullptr
        );
    }

    void load()
    {
        lv_screen_load(screen);
    }

}