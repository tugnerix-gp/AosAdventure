#include "Application.h"
#include "Syslog.h"
#include "RTC.h"

Syslog syslog;

void Syslog::write_date_time()
{
    char buf[32];
    struct tm now = mosrtc.getDateTime();
    strftime(buf, sizeof(buf), DATE_PATTERN_Ymd, &now);
    file.PRINT_VAR(buf);
    file.PRINT(";");
    strftime(buf, sizeof(buf), TIME_PATTERN_HM, &now);
    file.PRINT_VAR(buf);
    file.PRINT(";");
}
