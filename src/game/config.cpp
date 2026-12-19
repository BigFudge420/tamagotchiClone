#include <Arduino.h>
#include "./config.h"
#include "./state.h"

// --- Global Variable Definitions ---
Screen screen = START;
bool screenChanged = true;
bool songPlaying = false;
uint8_t selected = 0;
uint8_t frame = 0;
uint8_t flowerHealth = 5;
unsigned long frameStarted = 0;

Button fwdBtn{FWD_PIN};
Button bckBtn{BCK_PIN};
Button sltBtn{SLT_PIN};

int freeRAM()
{
  extern int __heap_start, *__brkval;

  int v;

  return (int)&v - (__brkval == 0
                        ? (int)&__heap_start
                        : (int)__brkval);
}

void updateButton(Button& b)
{
    b.pressed = false;
    bool raw = digitalRead(b.pin);

    if (b.lastRaw != raw)
    {
        b.lastRaw = raw;
        b.changedAt = millis();
    }

    if ((millis() - b.changedAt) > DEBOUNCE_MS && raw != b.stable)
    {
        b.stable = raw;

        if (b.stable == LOW)
        {
            b.pressed = true;
        }
    }
}

