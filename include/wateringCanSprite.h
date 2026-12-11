#pragma once
#include <avr/pgmspace.h>
#include <stdint.h>

constexpr uint8_t WATERING_CAN_WIDTH = 51;
constexpr uint8_t WATERING_CAN_HEIGHT = 34;
constexpr uint8_t WATERING_CAN_X = 37;
constexpr uint8_t WATERING_CAN_Y = 18;

extern const unsigned char wateringCan[] PROGMEM;