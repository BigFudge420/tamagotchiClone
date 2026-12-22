#pragma once

#include <Arduino.h>

struct Button {
    uint8_t pin;
    bool stable = HIGH;
    bool pressed = false;
    bool lastRaw = HIGH;
    unsigned long changedAt = 0;

    Button(uint8_t p) : pin(p) {};
};

extern void initButtons(void);
extern void updateAllButtons(void);

extern Button fwdBtn;
extern Button bckBtn;
extern Button sltBtn;
