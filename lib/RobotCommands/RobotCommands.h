#pragma once

#define ENVIRONMENTAL_MEASURES_DONE = 9999999

enum class ErrorTypes {
    UNKNOWN_WEB_INTERFACE_MODE,

};

enum class AutonomousState {
  MOVING_FORWARD,
  MOVING_BACKWARD,
  STOPPING_BEFORE_MEASURING,
  STOPPING_BEFORE_SCANNING,
  ENVIRONMENTAL_MEASURE,
  SCANNING,
  STEERING,
  WAIT_FOR_DISTANCE,
  NONE
};

enum class RobotMode {
    MANUAL,
    AUTONOMOUS,
    ENVIRONMENTAL_MEASURE,
    SHUTDOWN
};

enum class CommandScope {
    MANUAL,
    AUTONOMOUS,
    BOTH
};

enum class CommandSource {
    WEB_INTERFACE,
    AUTONOMOUS,
};

enum class CommandType {
    CONNECTED,
    CONNECTION_REJECTED,
    DISCONNECTED,
    NONE,
    FORWARD_AUTO,
    BACKWARD_AUTO,
    BRAKE_AUTO,
    STEERING_AUTO_LEFT,
    STEERING_AUTO_RIGHT,
    ENVIRONMENTAL_MEASURE,
    MANUAL_DRIVE,
    STEERING_TRIMMER,
    RIGHT_LEFT_DISTANCES,
    CHANGE_MODE,
    POWERBUTTON,
    START,
    SHUTDOWN,
    ERROR_LOG
};

struct RobotCommands {
    CommandSource source;
    CommandScope scope;
    CommandType type;

    int throttleVal = 1500;
    int steeringVal = 1500;

    bool steeringTrimmPositive = false;
};

enum class SensorDirections {
    MID,
    LEFT,
    RIGHT
};

enum class ScanningState {
    WAITING,
    MOVING_LEFT,
    MOVING_RIGHT,
    MOVING_MID,
    SCANNING_LEFT,
    SCANNING_RIGHT,
    READY
};

enum class MeasurementTypes {
    TEMPERATURE,
    HUMIDITY,
    AQI,
    TVOC,
    ECO2,
    PM1,
    PM2_5,
    PM10,
    NONE
};

struct Measurement {
    MeasurementTypes type;
    float value;
};