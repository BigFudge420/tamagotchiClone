#pragma once
#include <Arduino.h>
#include <RtcUtility.h>
#include <RtcDateTime.h>

void rtcSetup();
RtcDateTime getDateTime();
