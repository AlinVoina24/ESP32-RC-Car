#include <BNO085Sensor.h>

bool BNO085Sensor::begin() {
    if (this->imu.begin(this->address, Wire, this->INTpin, this->RSTpin) == false) {
        return false;
    }

    if (this->imu.enableRotationVector(20) == false) {
        return false;
    }

    return true;
}

float BNO085Sensor::getYawInDegrees() {
    if (this->imu.wasReset()) {
        this->imu.enableRotationVector(20);
        return NAN;
    }

    if (!this->imu.getSensorEvent()) {
        return NAN;
    }

    if (this->imu.getSensorEventID() != SENSOR_REPORTID_ROTATION_VECTOR) {
        return NAN;
    }

   float yawDeg = this->imu.getYaw() * 180.0f / PI;
        
    if (yawDeg < 0) {
        yawDeg += 360.0f;
    }

    return yawDeg;
}