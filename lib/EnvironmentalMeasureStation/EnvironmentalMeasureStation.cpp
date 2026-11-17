#include <EnvironmentalMeasureStation.h>

EnvironmentalMeasureStation::EnvironmentalMeasureStation(EnvironmentalSensor** sensors, int sensorCount):
    sensors(sensors),
    sensorCount(sensorCount)
{
}

void EnvironmentalMeasureStation::startStation() {
    for (int i = 0; i < this->sensorCount; i++) {
        this->sensors[i]->begin();
    }
}

void EnvironmentalMeasureStation::resetStation() {
    this->measurements.clear();
    this->sensorIndex = 0;
}

bool EnvironmentalMeasureStation::readNextSensor() {
    if (this->sensorIndex < 0 || this->sensorIndex >= this->sensorCount) {
        this->sensorIndex = 0;
        return true;
    }

    if (!this->sensors[this->sensorIndex]->isMeasurementPending()) {
        this->sensors[this->sensorIndex]->requestMeasurement();
    }

    if (this->sensors[this->sensorIndex]->read()) {
        int measurementsCount = this->sensors[this->sensorIndex]->getMeasurementsCount();

        for (int i = 0; i < measurementsCount; i++) {
            this->measurements.push_back(this->sensors[this->sensorIndex]->getMeasurement(i));
        }

        this->sensorIndex++;
    }

    if (this->sensorIndex >= this->sensorCount) {
        this->sensorIndex = 0;
        return true;
    }

    return false;
}

std::vector<Measurement> EnvironmentalMeasureStation::getMeasurements() {
    return this->measurements;
}