#include "Robot_Sensors.h"
#include "Wheel_Control.h"

#define LIGHT_L PB1
#define LIGHT_C PB0
#define LIGHT_R PC5
#define SONIC_TRIG PA6
#define SONIC_ECHO PA7

static int MAX_SEARCH = 120;
static bool hasSearched = false;

constexpr float SPEED_OF_SOUND = 0.0343; //cm per microsecond
constexpr float SAFE_DIST = 15;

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
    // Resulting suggestion: move sensor closer to ground. <--DONE

    //Stop if too close to something
    if (GetDistance() <= SAFE_DIST) {
        SetMovement(0, 0);
        return;
    }

    if (GetLeftLine() && !GetRightLine()) {
        Serial.println("Steering LEFT");
        SetMovement(20, 50); //If left is triggered, go left
        hasSearched = false; //If it moves, allow it to search again
    } else if (GetRightLine() & !GetLeftLine()) {
        Serial.println("Steering RIGHT");
        SetMovement(50, 20); //If right is triggered, go right
        hasSearched = false;
    } else if (GetCentreLine()) {
        Serial.println("Steering CENTER");
        SetMovement(50, 50); //If the center sensor is on the line (and neither of the others happened), just keep going
        hasSearched = false;
    } else if (!hasSearched) {
        Serial.println("SEARCHING");
        LineSearch(); //If anything else (nothing, or some weird unexpected combo), look for a new line
    } else {
        Serial.println("STATIONARY");
        SetMovement(0, 0); //If anything else (nothing, or some weird unexpected combo), don't do anything
    }
}

void LineSearch() {
    int search = 1;
    SetMovement(-35, 35);
    //Could use imu for orientation (360 degrees) instead of just a timer?
    //Search for a line
    while (search < MAX_SEARCH && !GetLeftLine() && !GetCentreLine() && !GetRightLine()) {
        delay(50);
        Serial.print("Search count: ");
        Serial.println(search);
        search++;
    }
    SetMovement(0, 0);
    hasSearched = true;
    if (!GetLeftLine() && !GetCentreLine() && !GetRightLine()) {
        Serial.println("Search FAILED");
        return;
    }
    Serial.println("Search COMPLETED");
    //Align to a found line
    while (!GetCentreLine()) {
        if (GetLeftLine()) {
            SetMovement(0, 30);
        } else if (GetRightLine()) {
            SetMovement(30, 0);
        }
        delay(10);
        SetMovement(0, 0);
    }
}

float GetDistance() {
    digitalWrite(SONIC_TRIG, LOW);
    delayMicroseconds(2);
    digitalWrite(SONIC_TRIG, HIGH);
    delayMicroseconds(10);
    digitalWrite(SONIC_TRIG, LOW);

    float duration = pulseIn(SONIC_ECHO, HIGH);
    float distance = SPEED_OF_SOUND * duration / 2;
    Serial.print("DISTANCE: ");
    Serial.println(distance);
    return distance;
}
