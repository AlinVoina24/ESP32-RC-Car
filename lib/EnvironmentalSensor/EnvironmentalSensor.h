#pragma once

#include <RobotCommands.h>

class EnvironmentalSensor {
    protected:
        bool measurementPending = false;

    public:
        virtual bool begin() = 0;
        virtual void requestMeasurement() = 0;

        bool isMeasurementPending() {
            return measurementPending;
        };
        
        virtual bool read() = 0;

        virtual int getMeasurementsCount() = 0;
        virtual Measurement getMeasurement(int index) = 0;

        virtual ~EnvironmentalSensor() = default;

}; 