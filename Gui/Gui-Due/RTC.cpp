#include <TimeLib.h>
#include "Modules.h"

A_RTC::A_RTC()
    :
    tz(dstRule, stdRule)
{
}

void A_RTC::setup()
{
    setTime(0);
}

void A_RTC::set_time(uint32_t time_unix_utc) {
    setTime(time_unix_utc); // UNIX time is needed!
    sync = true;
}

uint32_t A_RTC::get_time()
{
    // now returns UNIX TIME(Seconds since 1970),
    return now();
}


struct tm A_RTC::getDateTime(uint32_t time)
{
    const time_t t = time;
    struct tm *tp = localtime(&t);
    return *tp;
}

struct tm A_RTC::getDateTime()
{
    return getDateTime(tz.toLocal(get_time()));
}

struct tm A_RTC::getDateTimeUTC()
{
    return getDateTime(get_time());
}

int16_t A_RTC::year(struct tm *date_time)
{
    return date_time->tm_year + 1900;
}

int8_t A_RTC::month(struct tm *date_time)
{
    return date_time->tm_mon + 1;
}

int8_t A_RTC::day(struct tm *date_time)
{
    return date_time->tm_mday;
}

int8_t A_RTC::hour(struct tm *date_time)
{
    return date_time->tm_hour;
}

int8_t A_RTC::minute(struct tm *date_time)
{
    return date_time->tm_min;
}

int8_t A_RTC::second(struct tm *date_time)
{
    return date_time->tm_sec;
}
