#pragma once

#include <DistanceSensor.h>
#include <RobotComponent.h>
#include <I2CBusManager.h>

#include <VL53L1X.h>

class ToFsensor : public DistanceSensor {
    private:
        VL53L1X sensor;
        I2CBusManager& busManager;

        int SDA_pin;
        int SCL_pin;

        unsigned long lastSampleTime = 0;
        bool checkLastSampleTime(unsigned long now, unsigned long upperLimit);
    
    public:
        ToFsensor(I2CBusManager&);

        bool begin() override;
        float getDistance() override;

        void checkComponent() override;

};