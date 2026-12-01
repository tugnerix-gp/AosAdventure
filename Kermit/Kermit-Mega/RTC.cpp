#include <TimeLib.h>
#include "Moduls.h"

A_RTC mosrtc;

A_RTC::A_RTC()
    :
    M_RTC()
{
}

void A_RTC::setup()
{
    // set to 2000
    setTime(UNIX_OFFSET); // UNIX time is needed!
}

void A_RTC::set_time(uint32_t time_unix_utc) {
    setTime(time_unix_utc); // UNIX time is needed!
    sync = true;
}

uint32_t A_RTC::get_time()
{
    // now returns UNIX TIME(Seconds since 1970),
    // we need Y2K time (Seconds since 2000)!
    return now() - UNIX_OFFSET;  // UNIX_OFFSET ist in <time.h> definiert!
}
