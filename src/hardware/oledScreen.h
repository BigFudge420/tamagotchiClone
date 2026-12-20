#pragma once
#include <Arduino.h>

void oledInit();
void startScreen();
void mainMenu();
void oledUpdate(const char *text, int x, int y, uint8_t size);
void drawSprite(const unsigned char *bitmap, uint8_t x, uint8_t y, uint8_t w,
                uint8_t h);
void drawFlowerScreen(const unsigned char *bitmap);
void clockScreen();