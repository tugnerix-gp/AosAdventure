#include <RTC.h>
#include "Modules.h"

A_RTC::A_RTC()
    :
    M_RTC()
{
}

void A_RTC::setup()
{
    setTime(0);
}

void A_RTC::set_time(uint32_t time_unix_utc) {
    RTCTime timeToSet = RTCTime(time_unix_utc);
    RTC.setTime(timeToSet); // we use unix time!
}

uint32_t A_RTC::get_time()
{
    // returns UNIX TIME(Seconds since 1970),
    // we need Y2K time (Seconds since 2000)!
    RTCTime currentTime;
    RTC.getTime(currentTime);
    return currentTime.getUnixTime();
}
