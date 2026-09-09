#include "oledScreen.h"
#include "config.h"
#include "startingSong.h"
#include "state.h"
#include "screenControls.h"
#include "babySkeletonSprite.h"
#include "flowerSprite.h"
#include "rtcModule.h"
#include "flowerProgression.h"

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
    flowerProgression();
  
    if (debounce(backPin))
    {
      tone(buzzerPin, 300, 100);
      screen = MAIN_MENU;
      screenChanged = true;
      break;
    }

    if (debounce(selectPin))
    {
      waterFlower();
      tone(buzzerPin, 300, 100);
      break;
    }

    if (millis() - frameStarted > frameDuration && flowerHealth > 0)
    {
      const unsigned char* framePtr = (const unsigned char*)pgm_read_ptr(&flowerBitmap_allArray[frame]);
      drawSprite(framePtr);
      frameStarted = millis();

      frame = (frame + 1) % flowerBitmap_allArray_LEN;
    }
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