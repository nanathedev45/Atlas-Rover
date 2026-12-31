#include <Arduino.h>
#include <PS4Controller.h>
#include <Servo.h>
#include "Steering.h"

Servo steerServo;

static const int DEAD_ZONE = 8;

void turning() {
    static int lastDirection = 0;

    // The stick reads -128 to 127. Near the centre, or with R3 held, go straight
    int stick = PS4.RStickX();
    int deg = 90;
    if (abs(stick) > DEAD_ZONE && !PS4.R3()) {
        deg = map(stick, -128, 127, 0, 180);
    }
    steerServo.write(deg);

    int direction = (deg > 90) - (deg < 90);
    if (direction != lastDirection) {
        if (direction < 0) {
            Serial.println("Steering engaged, turning left");
        } else if (direction > 0) {
            Serial.println("Steering engaged, turning right");
        } else {
            Serial.println("Steering disengaged");
        }
        lastDirection = direction;
    }
}
