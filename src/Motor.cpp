#include <Arduino.h>
#include <PS4Controller.h>
#include "Motor.h"
#include "Pins.h"

void drive(int actualSpeed) {
    Serial.println("Drive mode");
    analogWrite(ENA, actualSpeed);
    analogWrite(ENB, actualSpeed);
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);
    digitalWrite(IN3, HIGH);
    digitalWrite(IN4, LOW);
}

void reverse(int actualSpeed) {
    Serial.println("Reverse mode");
    analogWrite(ENA, actualSpeed);
    analogWrite(ENB, actualSpeed);
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, HIGH);
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, HIGH);
}

void stop() {
    Serial.println("Stationary mode");
    digitalWrite(ENA, LOW);
    digitalWrite(ENB, LOW);
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, LOW);
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, LOW);
}

void move(int speed, int actualSpeed) {
    if (PS4.PSButton()) {
        Serial.println("PS button pressed, emergency stop activated");
        speed = 0;
    }
    if (speed > 0) {
        drive(actualSpeed);
    } else if (speed<0) {
        reverse(actualSpeed);
    } else if (speed == 0) {
        stop();
    }
}
