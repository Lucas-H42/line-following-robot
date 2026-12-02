#include "Robot_Sensors.h"
#include "Wheel_Control.h"

#define LIGHT_L PB1
#define LIGHT_C PB0
#define LIGHT_R PC5
#define SONIC_TRIG PA6
#define SONIC_ECHO PA7

void SetupRobotSensors() {
    pinMode(LIGHT_L, INPUT);
    pinMode(LIGHT_C, INPUT);
    pinMode(LIGHT_R, INPUT);

    pinMode(SONIC_TRIG, OUTPUT);
    pinMode(SONIC_ECHO, INPUT);
}

int GetLeftLine() {
    return !digitalRead(LIGHT_L);
}

int GetCentreLine() {
    return !digitalRead(LIGHT_C);
}

int GetRightLine() {
    return !digitalRead(LIGHT_R);
}

//The check and movement logic
void RunSteering() {
  // IMPORTANT NOTE:
  // Sensor appears to be unable to reliably trigger when further from the ground.
  // Resulting suggestion: move sensor closer to ground.
  if (GetLeftLine() && !GetRightLine()) {
    Serial.println("Steering LEFT");
    SetMovement(30,50); //If left is triggered, go left
  } else if (GetRightLine() & !GetLeftLine()) {
    Serial.println("Steering RIGHT");
    SetMovement(50,30); //If right is triggered, go right
  } else if (GetCentreLine()) {
    Serial.println("Steering CENTER");
    SetMovement(50,50); //If the center sensor is on the line (and neither of the others happened), just keep going
  } else {
    Serial.println("STATIONARY");
    SetMovement(0,0); //If anything else (nothing, or some weird unexpected combo), don't do anything
  }
}
