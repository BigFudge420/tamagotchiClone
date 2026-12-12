#include "./state.h"
#include "./config.h"
#include "../hardware/rtcModule.h"
#include <RtcDS1302.h>
#include "../hardware/oledScreen.h"

uint32_t lastWatered = 0;

void flowerProgression()    
{
    static unsigned long lastCheck = 0;
    if (millis() - lastCheck < 500) return;
    lastCheck = millis();

    uint32_t now = getDateTime().Unix32Time();
    
    if (lastWatered == 0 || now < lastWatered)
    {
        lastWatered = now;
        return;
    }

    uint32_t timeElapsed = now - lastWatered;
    uint32_t decaySteps = timeElapsed / flowerDecayCooldown;
    
    if (decaySteps > 0 && flowerHealth > 0)
    {
        if (decaySteps >= flowerHealth)
        {
            flowerHealth = 0;
        }

        else
        {
            flowerHealth -= decaySteps;
        }

        lastWatered += decaySteps * flowerDecayCooldown;
    }

    if (flowerHealth == 0) 
    {
        // code to display flower death or smn, implement later
        oledUpdate("Flower dead.", 0, 0, 2);
    }
}

void waterFlower()
{
   if(flowerHealth < 5) {
    flowerHealth++;
   }

    lastWatered = getDateTime().Unix32Time();
}
