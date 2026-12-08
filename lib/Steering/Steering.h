#pragma once

#include <DirectionControl.h>
#include <IMUsensor.h>

class Steering {
    private:
        DirectionControl& direction;
        IMUsensor& imu;

        float target = 0;
        float integral = 0;
        float previousError = 0;
        unsigned long previousTime = 0;

        float Kp = 0.5;
        float Ki = 0;
        float Kd = 0;

        float normaliseAngle(float, float, float);

    public:
        Steering(DirectionControl&, IMUsensor&);

        int getNeutralValue();
        void toNeutral();

        void setSteeringValue(int);
        void steeringOffset(bool);

        bool begin();
        bool setAtarget(float);
        bool steer();

        
};