#include <MotorControl.h>

MotorControl::MotorControl(int throttlePin) {
    this->throttle.attach(throttlePin, 1000, 2000);
    this->throttle.setPeriodHertz(50);
}

int MotorControl::normaliseThrottleVal(int throttleVal) {
    int toLow = 1000, toHigh = 2000;

    if (this->throttleOffset < 0) {
        toHigh = 2000 + 2*this->throttleOffset;
    } else {
        toLow = 1000 + 2*this->throttleOffset;
    }

    int normalisedThrottleVal = map(throttleVal, 1000, 2000, toLow, toHigh);

    return normalisedThrottleVal;
}

void MotorControl::setToNeutral() {
    this->throttleVal = 1500 + this->throttleOffset;
    this->throttle.writeMicroseconds(this->throttleVal);
}

void MotorControl::forward() {
    this->throttleVal = this->normaliseThrottleVal(1615);
    this->throttle.writeMicroseconds(this->throttleVal);
}

void MotorControl::backward() {
    this->throttleVal = this->normaliseThrottleVal(1385);
    this->throttle.writeMicroseconds(this->throttleVal);
}

void MotorControl::brake() {
    this->throttleVal = 1500 + this->throttleOffset;
    this->throttle.writeMicroseconds(this->throttleVal);
}

void MotorControl::setThrottleVal(int bruteNewThrottle) {
    this->throttleVal = this->normaliseThrottleVal(bruteNewThrottle);
    this->throttle.writeMicroseconds(this->throttleVal);
}

void MotorControl::updateThrottleOffset(bool positive) {
    if (positive) {
        if (this->throttleOffset < 200) {
            this->throttleOffset += 10;
        }
    } else {
        if (this->throttleOffset > -200) {
            this->throttleOffset -= 10;
        }
    }
}