//#define DEBUG

#include "RTC.h"
#include "Modules.h"

void NtpClient::setup()
{
    RTC.begin();
    NTP_Service::setup();
}

void NtpClient::set_time(unsigned long epoch, bool is_time_set)
{
    char buf[32];
    mosrtc.set_time(epoch); // UNIX time UTC is needed!
    struct tm now = mosrtc.getDateTime();
    strftime(buf, sizeof(buf), DATE_TIME_PATTERN, &now);
    if (!is_time_set){
        mosrtc.sync = true;
        if (SYSLOGP_INFO){
            SYSLOGP("NTP set time: ");
            SYSLOGP_VAR(buf);
            SYSLOGP_END;
        }
    } else {
        if (SYSLOGP_DEBUG){
            SYSLOGP("NTP update time: ");
            SYSLOGP_VAR(buf);
            SYSLOGP_END;
        }
    }
}
