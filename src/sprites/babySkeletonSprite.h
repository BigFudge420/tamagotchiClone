#pragma once
#include <avr/pgmspace.h>
#include <stdint.h>

constexpr uint8_t SKELETON_WIDTH = 16;
constexpr uint8_t SKELETON_HEIGHT = 31;
constexpr uint8_t SKELETON_X = 56;
constexpr uint8_t SKELETON_Y = 15;

extern const unsigned char babySkeletonFrame0[] PROGMEM;
extern const int babySkeletonAllArray_LEN;
extern const unsigned char *babySkeletonAllArray[];
