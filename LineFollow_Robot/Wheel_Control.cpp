#include "Wheel_Control.h"

#define L_FORWARD PB4
#define L_BACK PB5
#define R_FORWARD PC0
#define R_BACK PC1
#define L_SPEED PC6
#define R_SPEED PC7
//NOTE: R WHEEL BLUE WIRE (might) NEED RE-SOLDERING

constexpr int MAX_SPEED = 255;
constexpr float WHEEL_MAX = 100;
constexpr float WHEEL_MIN = -1 * WHEEL_MAX;
static int lastWheels[2] = {-1, -1}; //To be safe (so it will init at 0)

void SetupWheels() {
    pinMode(L_FORWARD, OUTPUT);
    pinMode(L_BACK, OUTPUT);
    pinMode(R_FORWARD, OUTPUT);
    pinMode(R_BACK, OUTPUT);
    pinMode(L_SPEED, OUTPUT);
    pinMode(R_SPEED, OUTPUT);

    SetMovement(0, 0);
}

void SetMovement(const int lWheel, const int rWheel) {
    // Check if the new movement is the same as the last
    // If so, ignore it
    if (lastWheels[0] == lWheel && lastWheels[1] == rWheel)
    { return; }

    //Values can be -100 to 100, as a % of top speed
    Serial.print("L Wheel drctn: ");
    if (lWheel > 0) {
        digitalWrite(L_BACK, LOW);
        digitalWrite(L_FORWARD, HIGH);
        Serial.print("FWD");
    } else if (lWheel < 0) {
        digitalWrite(L_FORWARD, LOW);
        digitalWrite(L_BACK, HIGH);
        Serial.print("BWD");
    } else if (lWheel == 0) {
        digitalWrite(L_FORWARD, LOW);
        digitalWrite(L_BACK, LOW);
        Serial.print("NONE");
    }
    const int lPWM = abs(constrain(lWheel, WHEEL_MIN, WHEEL_MAX)) * MAX_SPEED / WHEEL_MAX;
    analogWrite(L_SPEED, lPWM);
    lastWheels[0] = lWheel;

    Serial.print("\tR Wheel drctn: ");
    if (rWheel > 0) {
        digitalWrite(R_BACK, LOW);
        digitalWrite(R_FORWARD, HIGH);
        Serial.print("FWD");
    } else if (rWheel < 0) {
        digitalWrite(R_FORWARD, LOW);
        digitalWrite(R_BACK, HIGH);
        Serial.print("BWD");
    } else if (rWheel == 0) {
        digitalWrite(R_FORWARD, LOW);
        digitalWrite(R_BACK, LOW);
        Serial.print("NONE");
    }
    const int rPWM = abs(constrain(rWheel, WHEEL_MIN, WHEEL_MAX)) * MAX_SPEED / WHEEL_MAX;
    analogWrite(R_SPEED, rPWM);
    lastWheels[1] = rWheel;
    Serial.println();
    Serial.print("LEFT speed: ");
    Serial.print(lPWM);
    Serial.print("\tRIGHT speed: ");
    Serial.print(rPWM);
    Serial.println();
}
