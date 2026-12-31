#include <Arduino.h>
#include <PS4Controller.h>
#include <Servo.h>
#include "Steering.h"

Servo steerServo;

void turning() {
    static int lastDirection = 0;

    // Each stick reads -128 to 127, so the difference is -255 to 255
    int steering = PS4.RStickX() - PS4.LStickX();
    int deg = map(steering, -255, 255, 0, 180);
    if (PS4.R1()) {
        deg = 90;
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
