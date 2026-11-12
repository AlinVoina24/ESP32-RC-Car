#pragma once

#include <EnvironmentalSensor.h>

#include <PMS.h>

class PMS5003: public EnvironmentalSensor {
    private:
        PMS pms;
        PMS::DATA data;

        int measurementsCount = 3;
        bool measurementPending = false;

    public:
        PMS5003(Stream&);

        bool begin() override;
        void requestMeasurement() override;
        bool read() override;

        int getMeasurementsCount() override;
        Measurement getMeasurement(int) override;
};