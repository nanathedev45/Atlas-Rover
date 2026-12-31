#include <Arduino.h>
#include <PS4Controller.h>
#include <Servo.h>
#include "Pins.h"
#include "Motor.h"
#include "Steering.h"
#include "GearBox.h"

int speed;
int actualSpeed;

void setup() {
    Serial.begin(115200);
    PS4.begin();
    pinMode(ENA, OUTPUT);
    pinMode(IN1, OUTPUT);
    pinMode(IN2, OUTPUT);
    pinMode(ENB, OUTPUT);
    pinMode(IN3, OUTPUT);
    pinMode(IN4, OUTPUT);
    steerServo.attach(steerPin);
    if (PS4.isConnected()) {
        Serial.println("Connected");
    }
}

void loop() {
    if (PS4.isConnected()) {
        PS4.setLed(0, 255, 0);
        PS4.sendToController();
        int throttle = PS4.R2Value();
        int brake = PS4.L2Value();
        speed = throttle - brake;
        actualSpeed = map(speed, -255, 255, 0, 1023);
        move(speed, actualSpeed);
        turning(steering, deg);
    } else {
        Serial.print("Fail");
    }
    delay(1000);
}
