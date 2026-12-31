#include <Arduino.h>
#include <PS4Controller.h>
#include "Pins.h"
#include "Motor.h"
#include "Steering.h"
#include "GearBox.h"
#include "Controller.h"

void setup() {
    Serial.begin(115200);
    pinMode(ENA, OUTPUT);
    pinMode(IN1, OUTPUT);
    pinMode(IN2, OUTPUT);
    pinMode(ENB, OUTPUT);
    pinMode(IN3, OUTPUT);
    pinMode(IN4, OUTPUT);
    stop();
    steerServo.attach(steerPin);
    PS4.begin();
    Serial.println("Waiting for controller");
}

void loop() {
    static bool wasConnected = false;
    bool connected = PS4.isConnected();

    if (connected != wasConnected) {
        Serial.println(connected ? "Connected" : "Disconnected");
        if (connected) {
            PS4.setLed(0, 255, 0);
            PS4.sendToController();
        }
        wasConnected = connected;
    }

    if (connected) {
        gearShift();
        updateRumble();
        move(PS4.R2Value() - PS4.L2Value());
        turning();
    } else {
        // Never keep driving on the last command after losing the controller
        stop();
    }
    delay(20);
}
