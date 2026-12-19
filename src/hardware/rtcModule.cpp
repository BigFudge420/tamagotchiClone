#include <Wire.h>
#include <RtcDS3231.h>
#include "../game/config.h"

RtcDS3231<TwoWire> rtc(Wire);

void rtcSetup()
{
    rtc.Begin();
    
    if (!rtc.GetIsRunning())
    {
        Serial.println(F("RTC was not actively running, starting oscillator..."));
        rtc.SetIsRunning(true);
    }

    RtcDateTime compiled = RtcDateTime(__DATE__, __TIME__);
    RtcDateTime now = rtc.GetDateTime();

    if (!rtc.IsDateTimeValid())
    {
        if (rtc.LastError() != 0)
        {
            Serial.println(F("RTC I2C ERROR"));
            Serial.println(rtc.LastError());
            return;
        }

        Serial.println(F("RTC lost confidence in the DateTime! (Power lost)"));
        rtc.SetDateTime(compiled);
    }
    else if (now < compiled)
    {
        Serial.println(F("RTC older than compiled time!"));
        rtc.SetDateTime(compiled);
    }
    else {
        Serial.println(F("No issues found in RTC"));
    }

}

RtcDateTime getDateTime()
{
    return rtc.GetDateTime();
}
