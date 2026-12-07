#pragma once

class IMUsensor {
    public:
        virtual bool begin() = 0;
        virtual float getYawInDegrees() = 0;

        virtual ~IMUsensor() = default;
};