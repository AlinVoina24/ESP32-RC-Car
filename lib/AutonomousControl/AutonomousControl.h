#pragma once

#include <RobotCommands.h>

#include <Arduino.h>

class AutonomousControl {
    private:
        AutonomousState state = AutonomousState::WAIT_FOR_DISTANCE;

        unsigned long lastEnvironmentalMeasureTime = millis();
        unsigned long steeringStartTime;
        unsigned long stoppingStartTime;

        AutonomousState lastStateBeforeEnvironmentalMeasure;

    public:
        AutonomousControl() = default;
        
        RobotCommands obstacleAvoidance(float forwardDistance = -1, float leftDistance = -1, float rightDistance = -1, bool steeringDone = false, bool measurementsDone = false);
        AutonomousState getState();

        void resetState();
};