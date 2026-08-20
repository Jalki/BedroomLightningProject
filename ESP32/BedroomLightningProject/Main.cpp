#include <stdio.h>
#include "screens/debug.h"
#include "app/app.h"

extern "C" void main_app(){
    Debug::begin();
    App::setup();

    while (true) {
        App::update();
        vTaskDelay(10 / portTICK_PERIOD_MS);
    }
}