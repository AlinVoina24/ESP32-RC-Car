#pragma once

#include <vector>

#include <EnvironmentalSensor.h>

class EnvironmentalMeasureStation {
    private:
        EnvironmentalSensor** sensors;
        int sensorCount;
        int sensorIndex = 0;

        std::vector<Measurement> measurements;

    public:
        EnvironmentalMeasureStation(EnvironmentalSensor**, int);

        void startStation();
        void resetStation();

        bool readNextSensor();
        std::vector<Measurement> getMeasurements();
};