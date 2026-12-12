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

  pinMode(selectPin, INPUT_PULLUP);
  pinMode(fwdPin, INPUT_PULLUP);
  pinMode(backPin, INPUT_PULLUP);
  pinMode(buzzerPin, OUTPUT);

  oledInit();
  rtcSetup(); 
}

void loop()
{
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
    if (debounce(backPin) || debounce(selectPin))
    {
      tone(buzzerPin, 300, 100);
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