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

    if (fwdBtn.pressed || sltBtn.pressed || bckBtn.pressed)
    {
        selected = 0;
        mainMenu();
        noTone(BZR_PIN);
        screen = MAIN_MENU;
        screenChanged = true;
        songPlaying = false;
    }
}

void handleGame()
{
    flowerProgression();

    if ((screenChanged || millis() - frameStarted > FRAME_DURATION) && flowerHealth > 0)
    {
        const unsigned char *framePtr = (const unsigned char *)pgm_read_ptr(&flowerBitmap_allArray[frame]);
        drawFlowerScreen(framePtr);
        frameStarted = millis();
        screenChanged = false;

        frame = (frame + 1) % flowerBitmap_allArray_LEN;
    }

    if (fwdBtn.pressed)
    {
        screen = ACTIONS;
        screenChanged = true;
        tone(BZR_PIN, 400, 100);
        return;
    }

    if (bckBtn.pressed)
    {
        tone(BZR_PIN, 300, 100);
        screen = MAIN_MENU;
        screenChanged = true;
        return;
    }

    if (sltBtn.pressed)
    {
        if (actions == 1)
        {
            waterFlower();
            tone(BZR_PIN, 300, 100);
            return;
        }
    }
}

void handleActions()
{
    if (bckBtn.pressed)
    {
        tone(BZR_PIN, 300, 100);
        screen = ACTIONS;
        screenChanged = true;
        actions = ((actions - 1) + 2) % 2;
        return;
    }

    if (sltBtn.pressed)
    {
        tone(BZR_PIN, 400, 100);
        screen = NEW_GAME;
        screenChanged = true;
        return;
    }
    
    if (fwdBtn.pressed)
    {
        tone(BZR_PIN, 300, 100);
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

    if (bckBtn.stable == LOW && fwdBtn.stable == LOW && (bckBtn.pressed || fwdBtn.pressed))
    {
        screen = CLOCK;
        screenChanged = true;
        tone(BZR_PIN, 400, 100);
        return;
    }

    if (sltBtn.pressed)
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

        tone(BZR_PIN, 300, 100);
        selected = 0;
    }

    if (fwdBtn.pressed)
    {
        selected = (selected + 1) % 3;

        tone(BZR_PIN, 300, 100);
        mainMenu();
    }

    if (bckBtn.pressed)
    {

        selected = (selected + 2) % 3;

        tone(BZR_PIN, 300, 100);
        mainMenu();
    }
}
