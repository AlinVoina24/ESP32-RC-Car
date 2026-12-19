#pragma once

enum class HealthStatus {
    OK,
    NO_I2C_CONNECTION_ToF_SENSOR
};

class RobotComponent {
    public:
        virtual HealthStatus health() = 0;
        virtual ~RobotComponent() = default;
};