#include <Arduino.h>
#include <PS4Controller.h>
#include <Servo.h>
int ENA;
int IN1;
int IN2;
int ENB;
int IN3;
int IN4;
int speed;
int actualSpeed;
int steering;
int deg;
int steerPin;
Servo steerServo;

int currentGear = 1;
bool lastL1State = false;
bool lastR1State = false;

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

void rumble() {
    PS4.setRumble(100, 200);
    PS4.sendToController();
    delay(200);
    PS4.setRumble(0, 0);
    PS4.sendToController();
}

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

void gearShift() {
    bool currentR1 = PS4.R1();
    bool currentL1 = PS4.L1();

    if (currentR1 && !lastR1State) {
        if (currentGear < 5) {
            currentGear++;
        }
        else {
            rumble();
        }
    }
    else if (currentL1 && !lastL1State) {
        if (currentGear > 1) {
            currentGear--;
        } else {
            rumble();
        }
        }

    lastL1State = currentL1;
    lastR1State = currentR1;
    }
