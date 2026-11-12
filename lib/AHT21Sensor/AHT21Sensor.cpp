#include <AHT21Sensor.h>

AHT21Sensor::AHT21Sensor():
    aht21(AHTXX_ADDRESS_X38, AHT2x_SENSOR)

{
}

bool AHT21Sensor::begin() {
    return this->aht21.begin();
}

void AHT21Sensor::requestMeasurement() {
    this->measurementPending = true;
}

bool AHT21Sensor::read() {
    if (!this->measurementPending) {
        return false;
    }

    float newTemperature = this->aht21.readTemperature();

    if (newTemperature == AHTXX_ERROR) {
        return false;
    }

    float newHumidity = this->aht21.readHumidity(AHTXX_USE_READ_DATA);

    if (newHumidity == AHTXX_ERROR) {
        return false;
    }

    this->temperature = newTemperature;
    this->humidity = newHumidity;

    this->measurementPending = false;

    return true;
}

int AHT21Sensor::getMeasurementsCount() {
    return this->measurementsCount;
}

Measurement AHT21Sensor::getMeasurement(int index) {
    Measurement measurement{};

    switch (index)
    {
    case 0: {
        measurement.type = MeasurementTypes::TEMPERATURE;
        measurement.value = this->temperature;

        break;
    }
    
    case 1: {
        measurement.type = MeasurementTypes::HUMIDITY;
        measurement.value = this->humidity;

        break;
    }

    default:
        measurement.type = MeasurementTypes::NONE;
        break;
    }

    return measurement;
}
