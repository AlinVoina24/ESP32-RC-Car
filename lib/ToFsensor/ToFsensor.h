#pragma once

#include <DistanceSensor.h>
#include <RobotComponent.h>
#include <I2CBusManager.h>

#include <VL53L1X.h>

class ToFsensor : public DistanceSensor, public RobotComponent {
    private:
        VL53L1X sensor;
        I2CBusManager& busManager;

        int SDA_pin;
        int SCL_pin;
    
    public:
        ToFsensor(I2CBusManager&);

        bool begin() override;
        float getDistance() override;

        HealthStatus health();

};