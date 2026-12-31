#include <Arduino.h>
#include <PS4Controller.h>
#include "GearBox.h"
#include "Controller.h"

int currentGear = 1;
bool lastL1State = false;
bool lastR1State = false;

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
