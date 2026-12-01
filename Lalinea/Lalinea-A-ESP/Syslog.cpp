
#include <DateTimePattern.h>
#include "Lalinea-Wifi.h"
#include "Syslog.h"


Syslog syslog;


void Syslog::write_date_time()
{
    time_t now;
    tm tm;
    char buf[32];
    time(&now);
    localtime_r(&now, &tm);
    strftime(buf, sizeof(buf), DATE_PATTERN_Ymd, &tm);
    file.PRINT_VAR(buf);
    file.PRINT(";");
    strftime(buf, sizeof(buf), TIME_PATTERN_HM, &tm);
    file.PRINT_VAR(buf);
    file.PRINT(";");
}
