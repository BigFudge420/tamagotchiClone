#include "./game/config.h"
#include "./game/screenControls.h"
#include "./game/startingSong.h"
#include "./game/state.h"
#include "./hardware/oledScreen.h"
#include "./hardware/rtcModule.h"
#include "./hardware/button.h"
#include "./hardware/buzzer.h"

void setup() {
    Serial.begin(9600);

    initButtons();
    initBuzzer();

    oledInit();
    rtcSetup();
}

void loop() {
    updateAllButtons();

    switch (getScreen()) {
    case Screen::START:
        startingSong();
        handleStartScreen();
        break;

    case Screen::MAIN_MENU:
        handleMainMenu();
        break;

    case Screen::NEW_GAME:
        handleGame();
        break;

    case Screen::ACTIONS:
        handleActions();
        break;

    case Screen::CLOCK:
        if (bckBtn.pressed || sltBtn.pressed) {
            toneLow();
            screenTransition(Screen::MAIN_MENU);
            break;
        }

        static unsigned long lastClockTick = 0;
        if (getStale() || millis() - lastClockTick > 500) {
            clockScreen();
            setStale(false);
            lastClockTick = millis();
        }
        break;
    }
}
