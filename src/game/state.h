#pragma once
#include <Arduino.h>

enum class Screen : uint8_t {
    START,
    MAIN_MENU,
    NEW_GAME,
    CLOCK,
    ACTIONS,
    COUNT
};
enum class MainMenuOption : uint8_t { NEW_GAME, LOAD_GAME, BACK, COUNT };
enum class Action : uint8_t { NONE, WATERING_CAN, COUNT };

template <typename E> void cycleEnum(E &val, bool fwdCycle) {
    uint8_t count = static_cast<uint8_t>(E::COUNT);
    uint8_t next = fwdCycle ? (static_cast<uint8_t>(val) + 1) % count
                            : (static_cast<uint8_t>(val) + count - 1) % count;
    val = static_cast<E>(next);
}

extern MainMenuOption &getMenuOption(void);
extern Action &getAction(void);
extern Screen getScreen(void);
extern bool getStale(void);
extern void setStale(bool val);
extern void screenTransition(Screen newScreen);

extern uint8_t flowerHealth;
