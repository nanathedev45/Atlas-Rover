#pragma once

void drive(int pwm);
void reverse(int pwm);
void stop();

// speed: -255 (full reverse) to 255 (full forward)
void move(int speed);
