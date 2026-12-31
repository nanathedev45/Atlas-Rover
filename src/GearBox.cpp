#include <Arduino.h>
#include <PS4Controller.h>
#include "GearBox.h"
#include "Controller.h"

static const int GEAR_COUNT = 5;
static const int GEAR_PERCENT[GEAR_COUNT] = {40, 55, 70, 85, 100};

static int currentGear = 1;

static void setGear(int gear) {
    if (gear < 1 || gear > GEAR_COUNT) {
        rumble();
        return;
    }
    currentGear = gear;
    Serial.print("Gear ");
    Serial.println(currentGear);
}

void gearShift() {
    static bool lastR1 = false;
    static bool lastL1 = false;
    bool r1 = PS4.R1();
    bool l1 = PS4.L1();

    // Shift once per press, not for as long as the button is held
    if (r1 && !lastR1) {
        setGear(currentGear + 1);
    } else if (l1 && !lastL1) {
        setGear(currentGear - 1);
    }

    lastR1 = r1;
    lastL1 = l1;
}

int applyGear(int pwm) {
    return pwm * GEAR_PERCENT[currentGear - 1] / 100;
}
