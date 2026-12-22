#include <ToFsensor.h>

ToFsensor::ToFsensor(I2CBusManager& busManagerRef):
    busManager(busManagerRef)
{
}

bool ToFsensor::checkLastSampleTime(unsigned long now, unsigned long upperLimit) {
    if (now - this->lastSampleTime >= upperLimit) {
        return true;
    }

    return false;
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
    this->lastSampleTime = millis();

    return true;
}

float ToFsensor::getDistance() {
    if (!sensor.dataReady()) {
        return -1;
    }

    this->sensor.read(false);
    this->lastSampleTime = millis();

    if(this->sensor.timeoutOccurred()) {
        return 300.0;
    }

    if (this->sensor.ranging_data.range_status != VL53L1X::RangeValid) {
        return 300.0;
    }

    return this->sensor.ranging_data.range_mm / 10.0;
}

void ToFsensor::checkComponent() {
    bool isComponentOk = true;
    if (!this->busManager.isI2CDeviceAlive(this->sensor.getAddress())) {

        this->addDiagnosis(
            ErrorType::NO_I2C_CONNECTION_TOF_SENSOR, 
            ErrorSource::SCANNER_TOF_SENSOR, 
            HealthStatus::NON_FUNCTIONAL
        );

        isComponentOk = false;
        return;
    }

    if (this->checkLastSampleTime(millis(), 400) && !sensor.dataReady()) {
        
        this->addDiagnosis(
            ErrorType::NOT_RESPONDING,
            ErrorSource::SCANNER_TOF_SENSOR,
            HealthStatus::NON_FUNCTIONAL
        );

        isComponentOk = false;
        return;
    }

    if (isComponentOk) {
        this->componentHealth = HealthStatus::OK;
    }
    
}