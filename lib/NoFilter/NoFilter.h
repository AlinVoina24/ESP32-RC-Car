#pragma once

#include <DistanceFilter.h>

class NoFilter : public DistanceFilter {
    public:
        float filterMeasurement(float measurement) override {
            return measurement;
        }

        void resetFilter() override {
            
        }
};