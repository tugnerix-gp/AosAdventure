#ifndef A_RTC_H_
#define A_RTC_H_

#include <M_RTC.h>


class A_RTC : public M_RTC
{
  private:

  public:

    A_RTC();
    void setup();
    void set_time(uint32_t time_unix_utc);
    uint32_t get_time();

};

extern A_RTC mosrtc;

#endif
