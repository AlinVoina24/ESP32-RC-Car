#include <ToFsensor.h>

ToFsensor::ToFsensor(I2CBusManager& busManagerRef):
    busManager(busManagerRef)
{
}

bool ToFsensor::begin() {

    this->sensor.setTimeout(100);

    if (!this->sensor.init()) {
        return false;
    }

    this->sensor.setDistanceMode(VL53L1X::Short);

    if (!this->sensor.setMeasurementTimingBudget(50000)) {
        return false;
    }

    this->sensor.startContinuous(50);

    return true;
}

float ToFsensor::getDistance() {
    if (!sensor.dataReady()) {
        return -1;
    }

    this->sensor.read(false);

    if(this->sensor.timeoutOccurred()) {
        return 300.0;
    }

    if (this->sensor.ranging_data.range_status != VL53L1X::RangeValid) {
        return 300.0;
    }

    return this->sensor.ranging_data.range_mm / 10.0;
}

HealthStatus ToFsensor::health() {
    if (!this->busManager.isI2CDeviceAlive(this->sensor.getAddress())) {
        return HealthStatus::NO_I2C_CONNECTION_ToF_SENSOR;
    }

    return HealthStatus::OK;
}