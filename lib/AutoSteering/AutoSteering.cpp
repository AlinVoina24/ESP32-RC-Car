#include <AutoSteering.h>

AutoSteering::AutoSteering(DirectionControl& directionRef, IMUsensor& imuRef):
    direction(directionRef),
    imu(imuRef)

{
};

bool AutoSteering::begin() {
    if(!this->imu.begin()) {
        return false;
    }

    return true;
}

float AutoSteering::normaliseAngle(float angleVal, float low, float high) {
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

bool AutoSteering::setAtarget(float degreesToSteer) {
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

bool AutoSteering::steer() {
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