#pragma once
#include <avr/pgmspace.h>

constexpr uint8_t FLOWER_WIDTH = 55;
constexpr uint8_t FLOWER_HEIGHT = 39;
constexpr uint8_t FLOWER_X = 38;
constexpr uint8_t FLOWER_Y = 14;

extern const int flowerBitmap_allArray_LEN;
extern const unsigned char* const flowerBitmap_allArray[2] PROGMEM;