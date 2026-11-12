#include <RobotCommands.h>
#include <string>

std::string autonomousStateToString(AutonomousState state) {
    if (state == AutonomousState::WAIT_FOR_DISTANCE) {
        return "WAIT_FOR_DISTANCE";
    }
    
    if (state == AutonomousState::MOVING_FORWARD) {
        return "MOVING_FORWARD";
    }

    if (state == AutonomousState::MOVING_BACKWARD) {
        return "MOVING_BACKWARD";
    }

    if (state == AutonomousState::STOPPING_BEFORE_MEASURING) {
        return "STOPPING_BEFORE_MEASURING";
    }

    if (state == AutonomousState::STOPPING_BEFORE_SCANNING) {
        return "STOPPING_BEFORE_SCANNING";
    }

    if (state == AutonomousState::SCANNING) {
        return "SCANNING";
    }

    if (state == AutonomousState::STEERING) {
        return "STEERING";
    }

    if (state == AutonomousState::ENVIRONMENTAL_MEASURE) {
        return "ENVIRONMENTAL_MEASURE";
    }

    return "UNKNOWN_STATE";
}

std::string robotModeToString(RobotMode mode) {
    if (mode == RobotMode::MANUAL) {
        return "MANUAL";
    }
    if (mode == RobotMode::AUTONOMOUS) {
        return "AUTONOMOUS";
    }

    return "UNKNOWN";
}

std::string measurementTypeToString(MeasurementTypes type) {
    if (type == MeasurementTypes::TEMPERATURE) {
        return "TEMPERATURE";
    }

    if (type == MeasurementTypes::HUMIDITY) {
        return "HUMIDITY";
    }

    if (type == MeasurementTypes::AQI) {
        return "AQI";
    }

    if (type == MeasurementTypes::TVOC) {
        return "TVOC";
    }

    if (type == MeasurementTypes::ECO2) {
        return "ECO2";
    }

    if (type == MeasurementTypes::PM1) {
        return "PM1";
    }

    if (type == MeasurementTypes::PM2_5) {
        return "PM2_5";
    }

    if (type == MeasurementTypes::PM10) {
        return "PM10";
    }

    if (type == MeasurementTypes::NONE) {
        return "NONE";
    }

    return "UNKNOWN";
}