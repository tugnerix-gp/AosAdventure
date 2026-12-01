//#define DEBUG

#include <MaikOS_SD.h>
#include "RTC.h"
#include "Application.h"
#include "Syslog.h"
#include "NtpClient.h"


NtpClient ntpclient;

void NtpClient::set_time(unsigned long epoch, bool is_time_set)
{
    char buf[32];
    mosrtc.set_time(epoch); // UNIX time UTC is needed!
    struct tm now = mosrtc.getDateTime();
    strftime(buf, sizeof(buf), DATE_TIME_PATTERN, &now);
    if (!is_time_set){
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
