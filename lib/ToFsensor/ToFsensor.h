#pragma once

#include <DistanceSensor.h>

#include <VL53L1X.h>

class ToFsensor : public DistanceSensor {
    private:
        VL53L1X sensor;

        int SDA_pin;
        int SCL_pin;
    
    public:
        ToFsensor() = default;

        bool begin() override;
        float getDistance() override;

};