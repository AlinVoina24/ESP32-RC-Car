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
#include <Robot.h>

MotorControl motors(27, 26);
UltrasonicSensor Hsensor(25, 34);
ToFsensor Tsensor;
SensorServo servo(33);
KalmanFilter kf = KalmanFilter(0.01f, 4.0f);
NoFilter nf;
Scanner scanner(Tsensor, nf, servo);
WebInterface webInt;
AutonomousControl autonomousControl;
Robot robot(motors, scanner, webInt, autonomousControl);

void setup() {
  Wire.begin(21, 22);
  Wire.setClock(400000);

  robot.startRobot();
}

void loop() {
    robot.update();
}