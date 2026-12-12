#pragma once
#include <Arduino.h>
#include <stdbool.h>
#include "./state.h"

// --- Hardware Pin Configurations ---
constexpr uint8_t fwdPin = 2;
constexpr uint8_t selectPin = 3;
constexpr uint8_t backPin = 4;
constexpr uint8_t buzzerPin = 5;
constexpr uint8_t sclkPin = 6;
constexpr uint8_t ioPin = 7;
constexpr uint8_t rstPin = 8;


// --- OLED Display Configurations ---
constexpr uint8_t SCREEN_WIDTH = 128;
constexpr uint8_t SCREEN_HEIGHT = 64;
constexpr int8_t OLED_RESET = -1;
constexpr uint8_t OLED_ADDRESS = 0x3C;

// --- Animation & Timing Configurations ---
constexpr unsigned long frameDuration = 500;
constexpr uint32_t flowerDecayCooldown = 5; 

// --- Global State Variables ---
extern Screen screen;
extern bool screenChanged;
extern bool songPlaying;
extern uint8_t selected;
extern uint8_t frame;
extern unsigned long frameStarted;

// --- Utility Functions ---
int freeRAM();
bool debounce(uint8_t pin);
