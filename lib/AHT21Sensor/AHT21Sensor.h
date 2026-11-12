#pragma once

#include <EnvironmentalSensor.h>

#include <AHTxx.h>

class AHT21Sensor : public EnvironmentalSensor {
    private:
        AHTxx aht21;
        int measurementsCount = 2;

        float temperature = -1000;
        float humidity = -1000;

    public:
        AHT21Sensor();

        bool begin() override;
        void requestMeasurement() override;
        bool read() override;

        int getMeasurementsCount() override;
        Measurement getMeasurement(int) override;
};