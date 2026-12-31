#include <Arduino.h>
#include <PS4Controller.h>
#include <Servo.h>
#include "Steering.h"

int steering;
int deg;
Servo steerServo;

void turning(int steering, int deg) {
    int left = PS4.LStickX();
    int right = PS4.RStickX();
    steering = right-left;
    Serial.println("Steering: "+steering);
    deg = map(steering, -255, 255, 0, 180);
    if (PS4.R1()) {
        Serial.println("R1 pressed, steering override activated, straightened");
        deg = 90;
    }
    steerServo.write(deg);
    if (deg < 90) {
        Serial.println("Steering engaged, turning left");
    } else if (deg > 90) {
        Serial.println("Steering engaged, turning right");
    } else if (deg == 90) {
        Serial.println("Steering disengaged");
    }
}
