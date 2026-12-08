#include <Steering.h>

Steering::Steering(DirectionControl& directionRef, IMUsensor& imuRef):
    direction(directionRef),
    imu(imuRef)

{
};

int Steering::getNeutralValue() {
    return this->direction.getNeutralSteeringValue();
}

void Steering::toNeutral() {
    this->direction.setToNeutral();
}

void Steering::setSteeringValue(int val) {
    this->direction.setSteeringVal(val);
}

void Steering::steeringOffset(bool positive) {
    this->direction.updateSteeringOffset(positive);
}

bool Steering::begin() {
    if(!this->imu.begin()) {
        return false;
    }

    return true;
}

float Steering::normaliseAngle(float angleVal, float low, float high) {
    float newAngle = angleVal;
    float k = high - low;

    while (newAngle >= high) {
        newAngle -= k;
    }

    while (newAngle < low) {
        newAngle += k;
    }

    return newAngle;
}

bool Steering::setAtarget(float degreesToSteer) {
    float currentDirection = this->imu.getYawInDegrees();

    if (isnan(currentDirection)) {
        return false;
    }

    this->target = this->normaliseAngle(currentDirection + degreesToSteer, 0, 360);

    this->integral = 0;
    this->previousError = 0;
    this->previousTime = 0;

    return true;
}

bool Steering::steer() {
    float currentDirection = this->imu.getYawInDegrees();

    if (isnan(currentDirection)) {
        return false;
    }

    float error = this->normaliseAngle(this->target - currentDirection, -180, 180);

    if (abs(error) <= 3.0) {
        this->direction.setToNeutral();
        return true;
    }

    unsigned long currentTime = micros();

    if (this->previousTime == 0) {
        previousTime = currentTime;
        this->previousError = error;
        return false;
    }

    float dt = (currentTime - this->previousTime) / 1000000.0f;
    this->integral += error * dt;

    float derivative = (error - this->previousError) / dt;

    float output = this->Kp * error + this->Ki * this->integral + this->Kd * derivative;
    output = constrain(output, -30.0f, 30.0f);
    float domainDifference = (1500.0f - 1100.0f) / 30.0f;
    output = output * domainDifference + 1500;

    this->direction.setSteeringVal(output);

    this->previousError = error;
    this->previousTime = currentTime;

    return false;
    
}