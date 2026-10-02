#pragma once
#include <Arduino.h>

void oledInit();
void startScreen();
void mainMenu();
void oledUpdate(const char* text, int x, int y, uint8_t size);
void drawSprite(const unsigned char* bitmap);
void drawFlowerScreen(const unsigned char* bitmap);
void clockScreen();