#include <DateTimePattern.h>
#include "Modules.h"
#include "Syslog.h"


void Syslog::write_date_time()
{
    char buf[32];
    time_t now;
    struct tm tm;
    time(&now);
    localtime_r(&now, &tm);
    strftime(buf, sizeof(buf), DATE_PATTERN_Ymd, &tm);
    file.PRINT_VAR(buf);
    file.PRINT(";");
    strftime(buf, sizeof(buf), TIME_PATTERN_HM, &tm);
    file.PRINT_VAR(buf);
    file.PRINT(";");
}
