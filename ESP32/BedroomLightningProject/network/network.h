#pragma once

namespace Network
{
    void begin();

    void update();

    void sendBrightness(uint8_t zone,
                        uint8_t value);

    void sendColor(uint8_t zone,
                   uint8_t r,
                   uint8_t g,
                   uint8_t b);
}