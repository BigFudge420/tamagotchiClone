#include "../game/config.h"
#include "./oledScreen.h"
#include "../game/state.h"
#include "../sprites/flowerSprite.h"
#include "../game/flowerProgression.h"
#include "../sprites/wateringCanSprite.h"

uint8_t actions = 0;

void handleStartScreen()
{
    if (screenChanged)
    {
        startScreen();
        screenChanged = false;
    }

    if (debounce(selectPin) || debounce(fwdPin) || debounce(backPin))
    {
        selected = 0;
        mainMenu();
        noTone(buzzerPin);
        screen = MAIN_MENU;
        screenChanged = true;
        songPlaying = false;
    }
}

void handleGame()
{
    flowerProgression();

    if ((screenChanged || millis() - frameStarted > frameDuration) && flowerHealth > 0)
    {
        const unsigned char *framePtr = (const unsigned char *)pgm_read_ptr(&flowerBitmap_allArray[frame]);
        drawFlowerScreen(framePtr);
        frameStarted = millis();
        screenChanged = false;

        frame = (frame + 1) % flowerBitmap_allArray_LEN;
    }

    if (debounce(fwdPin))
    {
        screen = ACTIONS;
        screenChanged = true;
        tone(buzzerPin, 400, 100);
        return;
    }

    if (debounce(backPin))
    {
        tone(buzzerPin, 300, 100);
        screen = MAIN_MENU;
        screenChanged = true;
        return;
    }

    if (debounce(selectPin))
    {
        if (actions == 1)
        {
            waterFlower();
            tone(buzzerPin, 300, 100);
            return;
        }
    }
}

void handleActions()
{
    if (debounce(backPin))
    {
        tone(buzzerPin, 300, 100);
        screen = ACTIONS;
        screenChanged = true;
        actions = ((actions - 1) + 2) % 2;
        return;
    }

    if (debounce(selectPin))
    {
        tone(buzzerPin, 400, 100);
        screen = NEW_GAME;
        screenChanged = true;
        return;
    }
    
    if (debounce(fwdPin))
    {
        tone(buzzerPin, 300, 100);
        screen = ACTIONS;
        screenChanged = true;
        actions = (actions + 1) % 2;
        return;
    }

    if (screenChanged && actions == 0)
    {
        oledUpdate("No action selected", 0, 0, 1);
        screenChanged = false;
    }

    if (screenChanged && actions == 1)
    {
        drawSprite(wateringCan, WATERING_CAN_X, WATERING_CAN_Y, WATERING_CAN_WIDTH, WATERING_CAN_HEIGHT);
        screenChanged = false;
    }
}

void handleMainMenu()
{
    if (screenChanged)
    {
        mainMenu();
        screenChanged = false;
    }

    if (digitalRead(fwdPin) == LOW && digitalRead(backPin) == LOW)
    {
        screen = CLOCK;
        screenChanged = true;
        tone(buzzerPin, 400, 100);
        return;
    }

    if (debounce(selectPin))
    {
        if (selected == 2)
        {
            screen = START;
            screenChanged = true;
        }
        else if (selected == 0)
        {
            screen = NEW_GAME;
            screenChanged = true;
        }

        else
        {
            oledUpdate("Loading game...", 0, 0, 1);
        }

        tone(buzzerPin, 300, 100);
        selected = 0;
    }

    if (debounce(fwdPin))
    {
        selected = (selected + 1) % 3;

        tone(buzzerPin, 300, 100);
        mainMenu();
    }

    if (debounce(backPin))
    {

        selected = (selected + 2) % 3;

        tone(buzzerPin, 300, 100);
        mainMenu();
    }
}
