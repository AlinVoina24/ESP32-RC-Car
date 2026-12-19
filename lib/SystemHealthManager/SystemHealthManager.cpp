#include <SystemHealthManager.h>

HealthStatus SystemHealthManager::checkComponentHealth(RobotComponent& component) {
    return component.health();
}