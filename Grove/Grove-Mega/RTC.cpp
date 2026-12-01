// Date and time functions using a DS1307 RTC connected via I2C and Wire lib

#include "Modules.h"

A_RTC mosrtc;

A_RTC::A_RTC()
    :
    M_RTC()
{
}

void A_RTC::setup () {
    if (! rtc.begin()) {
        LOGP_LN("Couldn't find RTC");
    } else if (! rtc.isrunning()) {
        LOGP_LN("RTC is NOT running, let's set the compile time!");
        // When time needs to be set on a new device, or after a power loss, the
        // following line sets the RTC to the date & time this sketch was compiled
        rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
    }
}

void A_RTC::set_time(uint32_t time_unix_utc) {
    // This line sets the RTC with an explicit date & time, for example to set
    // January 21, 2014 at 3am you would call:
    // rtc.adjust(DateTime(2014, 1, 21, 3, 0, 0));
    rtc.adjust(DateTime(time_unix_utc));
    char pattern[] = "YYYY/MM/DD-hh:mm:ss";
    char *time = rtc.now().toString(pattern);
    if (!sync){
        if (SYSLOGP_INFO){
            SYSLOGP("RTC UTC: ");
            SYSLOGP_VAR(time);
            SYSLOGP_END;
        }
    } else {
        if (SYSLOGP_DEBUG){
            SYSLOGP("RTC UTC: ");
            SYSLOGP_VAR(time);
            SYSLOGP_END;
        }
    }
    sync = true;
}

uint32_t A_RTC::get_time()
{
    DateTime t = rtc.now();
    return t.secondstime();
}
