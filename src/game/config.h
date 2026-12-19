#pragma once
#include <Arduino.h>
#include "./state.h"

// --- Hardware Pin Configurations ---
constexpr uint8_t FWD_PIN = 2;
constexpr uint8_t SLT_PIN = 3;
constexpr uint8_t BCK_PIN = 4;
constexpr uint8_t BZR_PIN = 8;

// --- OLED Display Configurations ---
constexpr uint8_t SCREEN_WIDTH = 128;
constexpr uint8_t SCREEN_HEIGHT = 64;
constexpr uint8_t OLED_ADDRESS = 0x3C;

// --- Animation & Timing Configurations ---
constexpr unsigned long FRAME_DURATION = 500;
constexpr uint32_t DECAY_COOLDOWN = 5; 
constexpr uint16_t DEBOUNCE_MS = 40;

// --- Global State Variables ---
extern Screen screen;
extern bool screenChanged;
extern bool songPlaying;
extern uint8_t selected;
extern uint8_t frame;
extern unsigned long frameStarted;
extern Button fwdBtn;
extern Button sltBtn;
extern Button bckBtn;

// --- Utility Functions ---
int freeRAM();
void updateButton(Button& b);
