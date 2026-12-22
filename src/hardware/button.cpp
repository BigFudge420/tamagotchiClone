#include "./button.h"
#include <Arduino.h>
#include "../game/config.h"

Button fwdBtn{FWD_PIN};
Button bckBtn{BCK_PIN};
Button sltBtn{SLT_PIN};

static void updateButton(Button &b) {
    b.pressed = false;
    bool raw = digitalRead(b.pin);

    if (b.lastRaw != raw) {
        b.lastRaw = raw;
        b.changedAt = millis();
    }

    if ((millis() - b.changedAt) > DEBOUNCE_MS && raw != b.stable) {
        b.stable = raw;

        if (b.stable == LOW) {
            b.pressed = true;
        }
    }
}

void updateAllButtons(void) {
    updateButton(fwdBtn);
    updateButton(bckBtn);
    updateButton(sltBtn);
}

void initButtons(void) {
    pinMode(fwdBtn.pin, INPUT_PULLUP);
    pinMode(bckBtn.pin, INPUT_PULLUP);
    pinMode(sltBtn.pin, INPUT_PULLUP);
}
