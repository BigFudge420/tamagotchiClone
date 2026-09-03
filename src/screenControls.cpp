#include "config.h"
#include "oledScreen.h"
#include "state.h"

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