#pragma once

#include <RobotComponent.h>

class SystemHealthManager {
    public:
        SystemHealthManager() = default;

        HealthStatus checkComponentHealth(RobotComponent&);
};