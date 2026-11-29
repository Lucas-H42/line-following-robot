#include <Arduino.h>
#include <WSerial.h>
#include "Wheel_Control.h"
#include "Robot_Sensors.h"
#include "Board_Sensors.h"

constexpr int STEER_DELAY = 1000;
constexpr int SENSOR_DELAY = 3000;
static int lastSteer = 0;
static int lastSensor = 0;

/* 
Notes for self later:
  - Had to choose between one big .ino, multiple .ino's, and the .h/.cpp stuff
  - Had to make sure I wasn't going to fry the board with 5V in a 3.3V spot
  - Decided to add to git partway through (here)
  - Migrated to CLion cause I wanted to make my life EVen harder!
*/

void setup() {
  /*
  setup() code logic:
    - activate the board & serial communication
    - make sure it's talking to the ground board - TO DO
    - test each of the systems (IMU, baro/temp, GPS, Telemetry)
    - send ready msg
  */

  //Setup Serial communication
  if (StartComponent(Serial, "Serial"))
  { telemetry.serial.isActive = true; }
  else //Otherwise nuke it (gently)
  { telemetry.serial.isActive = false; }

  SetupWheels();
  SetupBoardSensors();
  SetupRobotSensors();
}

void loop() {
  /*
  loop() code logic:
    - If manual mode
      - If no command received
        - Do current command
      - When command received
        - Execute new command
    - If auto-follow mode
      - If mode-switch received, switch
      - If line tracked by middle, go forward
      - If line tracked by side, turn until middle
      - If line not tracked, start search
        -If search complete and no line found, wait for 
  */

  if (millis() - lastSteer >= STEER_DELAY) {
    //SensorTestCycle();
    Serial.print("LeftLight:");
    Serial.print(GetLeftSensor());
    Serial.print(",");
    Serial.print("CentreLight:");
    Serial.print(GetCentreSensor());
    Serial.print(",");
    Serial.print("RightLight:");
    Serial.print(GetRightSensor());
    Serial.println();

    //RunSteering();
    SetMovement(1,1);

    lastSteer = millis();
  }

  //Run the board sensors less often
  if (millis() - lastSensor >= SENSOR_DELAY) {
    SensorTestCycle();
    lastSensor = millis();
  }
}