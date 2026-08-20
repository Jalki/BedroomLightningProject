#include "dashboard.h"

#include <lvgl.h>

static lv_obj_t* screen;

namespace Dashboard
{

void create()
{
    screen = lv_obj_create(nullptr);

    lv_obj_set_style_bg_color(
        screen,
        lv_color_hex(0x111111),
        0
    );

    lv_obj_t* title = lv_label_create(screen);

    lv_label_set_text(title, "Bedroom Controller");

    lv_obj_align(title,
                 LV_ALIGN_TOP_MID,
                 0,
                 15);
}

void load()
{
    lv_screen_load(screen);
}

}