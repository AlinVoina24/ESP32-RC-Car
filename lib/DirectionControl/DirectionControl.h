#pragma once

#include <ESP32Servo.h>

class DirectionControl {
    private:
        Servo steering;

        int steeringVal;
        int steeringOffset = 0;

        int normaliseSteeringVal(int);

    public:
        DirectionControl(int);

        int getNeutralSteeringValue();
        void setToNeutral();

        void setSteeringVal(int);
        void updateSteeringOffset(bool);
};