#pragma once

#include <RobotComponent.h>

class DistanceSensor: public RobotComponent {
    public:
        virtual bool begin() = 0;
        virtual float getDistance() = 0;

        virtual ~DistanceSensor() = default;
};