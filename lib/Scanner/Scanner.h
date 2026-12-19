#pragma once

#include <RobotComponent.h>
#include <DistanceSensor.h>
#include <DistanceFilter.h>
#include <SensorServo.h>
#include <RobotCommands.h>

class Scanner: public RobotComponent{
    private:
        DistanceSensor& sensor;
        DistanceFilter& filter;
        SensorServo& servo;

        int sampleTimePeriod = 50;
        unsigned long lastSampleTime = 0;
        float MAX_JUMP = 50;
        int suspiciousCount = 0;
        float distance = 135;

        ScanningState scanningState = ScanningState::WAITING;
        unsigned long movingStartTime;
        float values[3];
        int sampleIndex = 0;
        unsigned long lastSampleTimeRL;
        float rightDistance = -1;
        float leftDistance = -1;

        bool distanceSensorNotResponding = false;

        float getMedian();
        bool checkLastSampleTime(unsigned long, unsigned long);

    public:
        Scanner(DistanceSensor&, DistanceFilter&, SensorServo&);

        void startScanner();
        bool update();
        float getFilteredDistance();
        void resetSensorFilter();

        bool scanning();
        void resetScanning();
        float getRightDistance();
        float getLeftDistance();

        HealthStatus health();
};