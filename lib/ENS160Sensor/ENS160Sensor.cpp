#include <ENS160Sensor.h>

bool ENS160Sensor::begin() {
    this->ens160.begin(&Wire, 0x52);

    if (!this->ens160.init()) {
        return false;
    }

    this->ens160.startStandardMeasure();
    
    return true;
}

void ENS160Sensor::requestMeasurement() {
    this->measurementPending = true;
}

bool ENS160Sensor::read() {
    if (!this->measurementPending) {
        return false;
    }

    this->ens160.wait();

    if (this->ens160.update() != RESULT_OK) {
        return false;
    }

    if (!this->ens160.hasNewData()) {
        return false;
    }

    this->aqi = this->ens160.getAirQualityIndex_UBA();
    this->tvoc = this->ens160.getTvoc();
    this->eCO2 = this->ens160.getEco2();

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

