#include <DirectionControl.h>

DirectionControl::DirectionControl( int steeringPin) {
    this->steering.attach(steeringPin, 1000, 2000);
    this->steering.setPeriodHertz(50);
}

int DirectionControl::normaliseSteeringVal(int steeringVal) {
    int toLow = 1100, toHigh = 1900;

    if (this->steeringOffset < 0) {
        toHigh = 1900 + 2*this->steeringOffset;
    } else {
        toLow = 1100 + 2*this->steeringOffset;
    }

    int normalisedSteeringVal = map(steeringVal, 1100, 1900, toLow, toHigh);

    return normalisedSteeringVal;
}

int DirectionControl::getNeutralSteeringValue() {
    return 1500 + this->steeringOffset;
}

void DirectionControl::setToNeutral() {
    this->steeringVal = 1500 + this->steeringOffset;
    this->steering.writeMicroseconds(this->steeringVal);
}

void DirectionControl::steeringRight() {
    this->steeringVal = this->normaliseSteeringVal(1900);
    this->steering.writeMicroseconds(this->steeringVal);
}

void DirectionControl::steeringLeft() {
    this->steeringVal = this->normaliseSteeringVal(1100);
    this->steering.writeMicroseconds(this->steeringVal);
}

void DirectionControl::steeringNeutral() {
    this->steering.writeMicroseconds(1500 + this->steeringOffset);
}

void DirectionControl::setSteeringVal(int bruteNewSteering) {
    this->steeringVal = this->normaliseSteeringVal(bruteNewSteering);
    this->steering.writeMicroseconds(this->steeringVal);
}

void DirectionControl::updateSteeringOffset(bool positive) {
    if (positive) {
        if (this->steeringOffset < 200) {
            this->steeringOffset += 10;
        }
    } else {
        if (this->steeringOffset > -200) {
            this->steeringOffset -= 10;
        }
    }
}