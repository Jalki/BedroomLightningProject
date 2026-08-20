#include "ui.h"

#include <lvgl.h>

#include "../screens/dashboard.h"
#include "../screens/lighting.h"
#include "../screens/settings.h"

namespace UI
{

void begin()
{
    lv_init();

    Dashboard::create();
}

void update()
{
    lv_timer_handler();
}

void showDashboard()
{
    Dashboard::load();
}

void showLighting()
{
    Lighting::load();
}

void showSettings()
{
    Settings::load();
}

}