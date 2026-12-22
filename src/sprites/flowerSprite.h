#pragma once
#include <avr/pgmspace.h>
#include <stdint.h>

constexpr uint8_t FLOWER_WIDTH = 27;
constexpr uint8_t FLOWER_HEIGHT = 38;
constexpr uint8_t FLOWER_X = 38;
constexpr uint8_t FLOWER_Y = 14;

extern const int flowerBitmap_allArray_LEN;
extern const unsigned char *const flowerBitmap_allArray[2] PROGMEM;
