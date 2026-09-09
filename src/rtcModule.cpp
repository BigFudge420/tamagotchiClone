#include <RtcDS1302.h>
#include "config.h"

ThreeWire myWire(ioPin, sclkPin, rstPin);
RtcDS1302<ThreeWire> rtc(myWire);

void rtcSetup()
{
    rtc.Begin();
    RtcDateTime compiled = RtcDateTime(__DATE__, __TIME__);
    RtcDateTime now = rtc.GetDateTime();

    if (rtc.GetIsWriteProtected())
    {
        rtc.SetIsWriteProtected(false);
    }

    if (!rtc.IsDateTimeValid() || now < compiled)
    {
        Serial.println(F("RTC lost confidence in the DateTime! (Power lost)"));
        rtc.SetDateTime(compiled);
    }

    if (!rtc.GetIsRunning())
    {
        Serial.println(F("RTC was not actively running, starting oscillator..."));
        rtc.SetIsRunning(true);
    }
}

RtcDateTime getDateTime()
{
    return rtc.GetDateTime();
}
