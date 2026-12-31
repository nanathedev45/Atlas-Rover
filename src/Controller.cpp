#include <Arduino.h>
#include <PS4Controller.h>
#include "Controller.h"

void rumble() {
    PS4.setRumble(100, 200);
    PS4.sendToController();
    delay(200);
    PS4.setRumble(0, 0);
    PS4.sendToController();
}
