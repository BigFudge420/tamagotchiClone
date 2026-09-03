#pragma once
#include <Arduino.h>

enum Screen : uint8_t {
    START,
    MAIN_MENU,
    NEW_GAME,
    CLOCK
};

extern Screen screen;