#ifndef A_RTC_H_
#define A_RTC_H_

#include <time.h>
#include <Timezone.h>
#include <DateTimePattern.h>


class A_RTC // M_RTC kann nicht verwendet werden da es zu Linker Problemen kommt ? 
{
  private:
    // Central European Time (Vienna)
    TimeChangeRule dstRule = {"CEST", Last, Sun, Mar, 2, 120};     // Central European Summer Time
    TimeChangeRule stdRule = {"CET ", Last, Sun, Oct, 3, 60};       // Central European Standard Time
    Timezone tz;

  public:

    bool sync = false;
    
    A_RTC();
    void setup();
    void set_time(uint32_t time_unix_utc);
    uint32_t get_time();

    struct tm getDateTime(uint32_t time);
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
