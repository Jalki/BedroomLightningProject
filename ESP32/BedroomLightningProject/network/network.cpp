#include "network.h"

#include <Arduino.h>

namespace Network
{

void begin()
{
    Serial.println("Network initialized");
}

void update()
{

}

void sendBrightness(uint8_t zone,
                    uint8_t value)
{
    Serial.printf(
        "Zone %d Brightness %d\n",
        zone,
        value
    );
}

void sendColor(uint8_t zone,
               uint8_t r,
               uint8_t g,
               uint8_t b)
{

}

}