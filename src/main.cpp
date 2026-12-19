#include <Arduino.h>
#include <Wire.h>

#include <MotorControl.h>
#include <UltrasonicSensor.h>
#include <ToFsensor.h>
#include <SensorServo.h>
#include <KalmanFilter.h>
#include <NoFilter.h>
#include <Scanner.h>
#include <WebInterface.h>
#include <AutonomousControl.h>
#include <AHT21Sensor.h>
#include <ENS160Sensor.h>
#include <PMS5003.h>
#include <EnvironmentalMeasureStation.h>
#include <SystemHealthManager.h>
#include <Robot.h>

MotorControl motors(27, 26);

ToFsensor Tsensor;
SensorServo servo(33);
KalmanFilter kf = KalmanFilter(0.01f, 4.0f);
NoFilter nf;
Scanner scanner(Tsensor, nf, servo);

WebInterface webInt;

AutonomousControl autonomousControl;

AHT21Sensor aht21;
ENS160Sensor ens160;
PMS5003 pms5003(34, 17);
EnvironmentalSensor* sensors[] = {&aht21, &ens160, &pms5003};
EnvironmentalMeasureStation enStation(sensors, sizeof(sensors) / sizeof(sensors[0]));

SystemHealthManager healthManager;

Robot robot(motors, scanner, enStation, webInt, autonomousControl, healthManager);

void setup() {
  Wire.begin(21, 22);
  Wire.setClock(400000);

  Serial.begin(115200);

  robot.startRobot();
}

void loop() {
    robot.update();
}