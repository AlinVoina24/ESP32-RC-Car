#pragma once

#include <EnvironmentalSensor.h>

#include <Arduino.h>
#include <PMS.h>

class PMS5003: public EnvironmentalSensor {
    private:
        HardwareSerial serial;

        PMS pms;
        PMS::DATA data;

        int RXpin;
        int TXpin;

        int measurementsCount = 3;

    public:
        PMS5003(int, int);

        bool begin() override;
        void requestMeasurement() override;
        bool read() override;

        int getMeasurementsCount() override;
        Measurement getMeasurement(int) override;
};