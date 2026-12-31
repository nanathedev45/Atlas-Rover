#include <Arduino.h>
#include <PS4Controller.h>
#include "Motor.h"
#include "Pins.h"
#include "GearBox.h"

// Only log when the mode changes, so the fast loop doesn't flood the serial port
static void logMode(const char *mode) {
    static const char *lastMode = nullptr;
    if (mode != lastMode) {
        Serial.println(mode);
        lastMode = mode;
    }
}

void drive(int pwm) {
    logMode("Drive mode");
    analogWrite(ENA, pwm);
    analogWrite(ENB, pwm);
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);
    digitalWrite(IN3, HIGH);
    digitalWrite(IN4, LOW);
}

void reverse(int pwm) {
    logMode("Reverse mode");
    analogWrite(ENA, pwm);
    analogWrite(ENB, pwm);
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, HIGH);
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, HIGH);
}

void stop() {
    logMode("Stationary mode");
    // digitalWrite() has no effect on a pin that analogWrite() has taken over
    analogWrite(ENA, 0);
    analogWrite(ENB, 0);
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, LOW);
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, LOW);
}

void move(int speed) {
    static bool emergencyStopped = false;

    if (PS4.PSButton()) {
        if (!emergencyStopped) {
            Serial.println("Emergency stop, release the triggers and press Options to reset");
        }
        emergencyStopped = true;
    } else if (emergencyStopped && PS4.Options() && speed == 0) {
        Serial.println("Emergency stop reset");
        emergencyStopped = false;
    }

    // analogWrite() is 8-bit by default, so the speed magnitude is the PWM value
    if (emergencyStopped || speed == 0) {
        stop();
    } else if (speed > 0) {
        drive(applyGear(speed));
    } else {
        reverse(applyGear(-speed));
    }
}
