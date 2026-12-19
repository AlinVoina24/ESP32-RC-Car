#pragma once

#include <Wire.h>

class I2CBusManager {
    public:
        I2CBusManager() = default;

        bool isI2CDeviceAlive(uint8_t);
};