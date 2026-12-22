#include "./screenControls.h"
#include "../hardware/oledScreen.h"
#include "../hardware/buzzer.h"
#include "../sprites/flowerSprite.h"
#include "../sprites/wateringCanSprite.h"
#include "./config.h"
#include "../hardware/button.h"
#include "./flowerProgression.h"
#include "./state.h"

void handleStartScreen() {
    if (getStale() && getScreen() == Screen::START) {
        startScreen();
        setStale(false);
    }

    if (fwdBtn.pressed || sltBtn.pressed || bckBtn.pressed) {
        songPlaying = false;
        noTone(BZR_PIN);
        screenTransition(Screen::MAIN_MENU);
        mainMenu();
    }
}

void handleGame() {
    flowerProgression();

    if ((getStale() || millis() - frameStarted > FRAME_DURATION) &&
        flowerHealth > 0) {
        const unsigned char *framePtr =
            (const unsigned char *)pgm_read_ptr(&flowerBitmap_allArray[frame]);
        drawFlowerScreen(framePtr);
        frameStarted = millis();
        setStale(false);

        frame = (frame + 1) % flowerBitmap_allArray_LEN;
    }

    if (fwdBtn.pressed) {
        screenTransition(Screen::ACTIONS);
        toneHigh();
        return;
    }

    if (bckBtn.pressed) {
        toneLow();
        screenTransition(Screen::MAIN_MENU);
        return;
    }

    if (sltBtn.pressed) {
        if (getAction() == Action::WATERING_CAN) {
            waterFlower();
            toneLow();
            return;
        }
    }
}

void handleActions() {
    if (bckBtn.pressed) {
        toneLow();
        screenTransition(Screen::ACTIONS);
        cycleEnum<Action>(getAction(), false);
        return;
    }

    if (sltBtn.pressed) {
        toneHigh();
        screenTransition(Screen::NEW_GAME);
        return;
    }

    if (fwdBtn.pressed) {
        toneLow();
        screenTransition(Screen::ACTIONS);
        cycleEnum<Action>(getAction(), true);
        return;
    }

    if (getStale() && getAction() == Action::NONE) {
        oledUpdate("No action selected", 0, 0, 1);
        setStale(false);
    }

    if (getStale() && getAction() == Action::WATERING_CAN) {
        drawSprite(wateringCan, WATERING_CAN_X, WATERING_CAN_Y,
                   WATERING_CAN_WIDTH, WATERING_CAN_HEIGHT);
        setStale(false);
    }
}

void handleMainMenu() {
    if (getStale()) {
        mainMenu();
        setStale(false);
    }

    if (bckBtn.stable == LOW && fwdBtn.stable == LOW &&
        (bckBtn.pressed || fwdBtn.pressed)) {
        screenTransition(Screen::CLOCK);
        toneHigh();
        return;
    }

    if (sltBtn.pressed) {
        if (getMenuOption() == MainMenuOption::BACK) {
            screenTransition(Screen::START);
        } else if (getMenuOption() == MainMenuOption::NEW_GAME) {
            screenTransition(Screen::NEW_GAME);
        } else if (getMenuOption() == MainMenuOption::LOAD_GAME) {
            oledUpdate("Loading game...", 0, 0, 1);
        }

        toneLow();
    }

    if (fwdBtn.pressed) {
        cycleEnum<MainMenuOption>(getMenuOption(), true);

        toneLow();
        mainMenu();
    }

    if (bckBtn.pressed) {

        cycleEnum<MainMenuOption>(getMenuOption(), false);

        toneLow();
        mainMenu();
    }
}
