#include <Arduino.h>
#include <Wire.h>

#include <MotorControl.h>
#include <DirectionControl.h>
#include <BNO085Sensor.h>
#include <Steering.h>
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
#include <Robot.h>

MotorControl motor(27);
DirectionControl direction(26);

BNO085Sensor bno085;
Steering steering(direction, bno085);

ToFsensor Tsensor;
SensorServo servo(33);
KalmanFilter kf = KalmanFilter(0.01f, 4.0f);
NoFilter nf;
Scanner scanner(Tsensor, nf, servo);

AHT21Sensor aht21;
ENS160Sensor ens160;
PMS5003 pms5003(34, 17);
EnvironmentalSensor* sensors[] = {&aht21, &ens160, &pms5003};

EnvironmentalMeasureStation enStation(sensors, sizeof(sensors) / sizeof(sensors[0]));
EnvironmentalMeasureStation emptyEnStation(nullptr, 0);

WebInterface webInt;

AutonomousControl autonomousControl;

Robot robot(motor, steering, scanner, emptyEnStation, webInt, autonomousControl);

void setup() {
  Wire.begin(21, 22);
  Wire.setClock(400000);

  Serial.begin(115200);

  robot.startRobot();
}

void loop() {
    robot.update();
}