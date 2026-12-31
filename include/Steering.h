#pragma once

#include <Servo.h>

extern int steering;
extern int deg;
extern Servo steerServo;

void turning(int steering, int deg);
