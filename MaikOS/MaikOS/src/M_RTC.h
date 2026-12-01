#ifndef M_RTC_H_
#define M_RTC_H_

#if (defined AVR) || (defined ARDUINO_ARCH_RENESAS)

#include <time.h>
#include <Timezone.h>
#include <DateTimePattern.h>

class M_RTC
{
  protected:

    // Central European Time (Vienna)
    TimeChangeRule dstRule = {"CEST", Last, Sun, Mar, 2, 120};     // Central European Summer Time
    TimeChangeRule stdRule = {"CET ", Last, Sun, Oct, 3, 60};       // Central European Standard Time
    Timezone tz;

    struct tm getDateTime(uint32_t time);

  public:

    bool sync = false;

    M_RTC();
    virtual ~M_RTC(){};
    virtual void set_time(uint32_t time_unix_utc) = 0;
    virtual uint32_t get_time() = 0;
    struct tm getDateTime();
    struct tm getDateTimeUTC();
    int16_t year(struct tm *date_time);
    int8_t month(struct tm *date_time);
    int8_t day(struct tm *date_time);
    int8_t hour(struct tm *date_time);
    int8_t minute(struct tm *date_time);
    int8_t second(struct tm *date_time);

};

#endif
#endif
