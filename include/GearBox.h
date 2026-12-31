#pragma once

// Changes gear on R1 (up) and L1 (down)
void gearShift();

// Scales a PWM value (0-255) to the current gear's top speed
int applyGear(int pwm);
