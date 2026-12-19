#include "./hardware/oledScreen.h"
#include "./game/config.h"
#include "./game/startingSong.h"
#include "./game/state.h"
#include "./hardware/screenControls.h"
#include "./sprites/babySkeletonSprite.h"
#include "./hardware/rtcModule.h"

void setup()
{
    Serial.begin(9600);

    pinMode(sltBtn.pin, INPUT_PULLUP);
    pinMode(fwdBtn.pin, INPUT_PULLUP);
    pinMode(bckBtn.pin, INPUT_PULLUP);
    pinMode(BZR_PIN, OUTPUT);

    oledInit();
    rtcSetup(); 
}

void loop()
{
    updateButton(fwdBtn);
    updateButton(sltBtn);
    updateButton(bckBtn);

    switch (screen)
    {
    case START:
        startingSong();
        handleStartScreen();
        break;

    case MAIN_MENU:
        handleMainMenu();
        break;

    case NEW_GAME:
        handleGame();
        break;

    case ACTIONS:
        handleActions();
        break;

    case CLOCK:
        if (bckBtn.pressed || sltBtn.pressed)
        {
        tone(BZR_PIN, 300, 100);
        screen = MAIN_MENU;
        screenChanged = true;
        break;
        }

        static unsigned long lastClockTick = 0;
        if (screenChanged || millis() - lastClockTick > 500)
        {
        clockScreen();
        screenChanged = false;
        lastClockTick = millis();
        }
        break;
    }
}
