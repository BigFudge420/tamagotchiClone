#include "./config.h"

// --- Global Variable Definitions ---
Screen screen = START;
bool screenChanged = true;
bool songPlaying = false;
uint8_t selected = 0;
uint8_t frame = 0;
uint8_t flowerHealth = 5;
unsigned long frameStarted = 0;

int freeRAM()
{
  extern int __heap_start, *__brkval;

  int v;

  return (int)&v - (__brkval == 0
                        ? (int)&__heap_start
                        : (int)__brkval);
}

bool debounce(uint8_t pin)
{
  static uint8_t lastState[NUM_DIGITAL_PINS] = {
      HIGH, HIGH, HIGH, HIGH, HIGH, HIGH, HIGH, HIGH,
      HIGH, HIGH, HIGH, HIGH, HIGH, HIGH, HIGH, HIGH,
      HIGH, HIGH, HIGH, HIGH
  };
  bool stateNow = digitalRead(pin);

  if (lastState[pin] == HIGH && stateNow == LOW)
  {
    delay(30);
    lastState[pin] = stateNow;
    return true;
  }

  lastState[pin] = stateNow;
  return false;
}