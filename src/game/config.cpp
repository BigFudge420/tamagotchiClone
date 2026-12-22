#include "./config.h"

// --- Global Variable Definitions ---
bool songPlaying = false;
uint8_t frame = 0;
uint8_t flowerHealth = 5;
unsigned long frameStarted = 0;

int freeRAM() {
    extern int __heap_start, *__brkval;

    int v;

    return (int)&v - (__brkval == 0 ? (int)&__heap_start : (int)__brkval);
}
