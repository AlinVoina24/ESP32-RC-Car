#pragma once

#include <ESP32Servo.h>

class MotorControl {
    private:
        Servo throttle;

        int throttleVal;
        int throttleOffset = 0;

        int normaliseThrottleVal(int);

    public:
        MotorControl(int);

        void setToNeutral();

        void forward();
        void backward();
        void brake();

        void setThrottleVal(int);
        void updateThrottleOffset(bool);
};