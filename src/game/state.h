#pragma once
#include <Arduino.h>

enum Screen : uint8_t {
    START,
    MAIN_MENU,
    NEW_GAME,
    CLOCK,
    ACTIONS
};

extern uint8_t flowerHealth;
extern Screen screen;