#pragma once

#include <queue>

#include <MotorControl.h>
#include <Scanner.h>
#include <EnvironmentalMeasureStation.h>
#include <WebInterface.h>
#include <AutonomousControl.h>
#include <SystemHealthManager.h>
#include <RobotCommands.h>
#include <testing_env.h>

#include <WiFi.h>

class Robot {
    private:
        MotorControl& motors;
        Scanner& scanner;
        EnvironmentalMeasureStation& enMeasureStation;
        WebInterface& webInt;
        AutonomousControl&  autonomousControl;
        SystemHealthManager healthManager;

        RobotMode mode = RobotMode::SHUTDOWN;
        AutonomousState lastState = AutonomousState::NONE;

        std::queue<RobotCommands> commandQueue;
        RobotCommands latestDriveCommand{};
        bool driveCommandReady= false;
        RobotCommands latestAutonomousCommand{};
        
        const char* ssid = ssid_TEST;
        const char* pass = pass_TEST;

        CommandType transformPowerButtonIntoCommand();

        void clearCommandsQueue();
        void reset();

        void startWifiConnection();
        bool isCommandValid(const RobotCommands&);

        void checkRobotHealth();

        void processComands();
        void executeCommand(const RobotCommands&);
    
    public:
        Robot(MotorControl&, Scanner&, EnvironmentalMeasureStation&, WebInterface&, AutonomousControl&, SystemHealthManager&);

        void startRobot();
        void update();
};