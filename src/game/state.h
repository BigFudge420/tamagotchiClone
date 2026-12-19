#pragma once
#include <Arduino.h>

enum Screen : uint8_t {
    START,
    MAIN_MENU,
    NEW_GAME,
    CLOCK,
    ACTIONS
};

struct Button {
    uint8_t pin;
    bool stable = HIGH;
    bool pressed = false;
    bool lastRaw = HIGH;
    unsigned long changedAt = 0;

    Button(uint8_t p) : pin(p) {};
};

extern uint8_t flowerHealth;
