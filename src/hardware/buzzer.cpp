#include "./buzzer.h"
#include <Arduino.h>
#include "../game/config.h"

void initBuzzer(void) { pinMode(BZR_PIN, OUTPUT); }

void zeroTone(void) { noTone(BZR_PIN); }

void toneLow(void) { tone(BZR_PIN, 300, 100); }

void toneHigh(void) { tone(BZR_PIN, 400, 100); }
