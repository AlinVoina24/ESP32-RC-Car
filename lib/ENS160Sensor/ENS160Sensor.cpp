#include <ENS160Sensor.h>

bool ENS160Sensor::begin() {
    if (!this->ens160.begin(Wire, ENS160_ADDRESS_HIGH)) {
        return false;
    }

    if (!this->ens160.setOperatingMode(SFE_ENS160_STANDARD)) {
        return false;
    }
    
    return true;
}

void ENS160Sensor::requestMeasurement() {
    this->measurementPending = true;
}

bool ENS160Sensor::read() {
    if (!this->measurementPending) {
        return false;
    }

    if(!this->ens160.checkDataStatus()) {
        return false;
    }

    this->aqi = this->ens160.getAQI();
    this->tvoc = this->ens160.getTVOC();
    this->eCO2 = this->ens160.getECO2();

    this->measurementPending = false;

    return true;
}

int ENS160Sensor::getMeasurementsCount() {
    return this->measurementsCount;
}

Measurement ENS160Sensor::getMeasurement(int index) {
    Measurement measurement{};

    switch (index)
    {
    case 0: {
        measurement.type = MeasurementTypes::AQI;
        measurement.value = this->aqi;

        break;
    }
    
    case 1: {
        measurement.type = MeasurementTypes::TVOC;
        measurement.value = this->tvoc;

        break;
    }

    case 2: {
        measurement.type = MeasurementTypes::ECO2;
        measurement.value = this->eCO2;

        break;
    }

    default:
        measurement.type = MeasurementTypes::NONE;
        break;
    }

    return measurement;
}

