#include <Arduino.h>
#include <PS4Controller.h>
#include "Controller.h"

static const unsigned long RUMBLE_MS = 200;

static bool rumbling = false;
static unsigned long rumbleStart = 0;

void rumble() {
    PS4.setRumble(100, 200);
    PS4.sendToController();
    rumbling = true;
    rumbleStart = millis();
}

void updateRumble() {
    if (rumbling && millis() - rumbleStart >= RUMBLE_MS) {
        PS4.setRumble(0, 0);
        PS4.sendToController();
        rumbling = false;
    }
}
