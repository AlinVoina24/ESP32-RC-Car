#pragma once

#include <IMUsensor.h>

#include <SparkFun_BNO08x_Arduino_Library.h>

class BNO085Sensor : public IMUsensor {
    private:
        BNO08x imu;

        int INTpin = 19;
        int RSTpin = 32;
        uint8_t address = 0x4B;

    public:
        bool begin() override;
        float getYawInDegrees() override;
};