#pragma once

#include <EnvironmentalSensor.h>

#include <SparkFun_ENS160.h>

class ENS160Sensor : public EnvironmentalSensor {
    private: 
        SparkFun_ENS160 ens160;

        uint8_t aqi = 0;
        uint16_t tvoc = 0;
        uint16_t eCO2 = 0;

        int measurementsCount = 3;

    public:
        ENS160Sensor() = default;

        bool begin() override;
        void requestMeasurement() override;
        bool read() override;

        int getMeasurementsCount() override;
        Measurement getMeasurement(int) override;
};