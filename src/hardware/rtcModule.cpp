#include <RtcDS1302.h>
#include "../game/config.h"

ThreeWire myWire(ioPin, sclkPin, rstPin);
RtcDS1302<ThreeWire> rtc(myWire);

void rtcSetup()
{
    rtc.Begin();
    
    if (rtc.GetIsWriteProtected())
    {
        rtc.SetIsWriteProtected(false);
    }

    if (!rtc.GetIsRunning())
    {
        Serial.println(F("RTC was not actively running, starting oscillator..."));
        rtc.SetIsRunning(true);
    }

    RtcDateTime compiled = RtcDateTime(__DATE__, __TIME__);
    RtcDateTime now = rtc.GetDateTime();

    if (!rtc.IsDateTimeValid() || now < compiled)
    {
        Serial.println(F("RTC lost confidence in the DateTime! (Power lost)"));
        rtc.SetDateTime(compiled);
    }

}

RtcDateTime getDateTime()
{
    return rtc.GetDateTime();
}
