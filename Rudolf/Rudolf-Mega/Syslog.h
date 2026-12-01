#ifndef SYSLOG_H_
#define SYSLOG_H_

#include <MaikOS_SD.h>

class Syslog : public MSyslog
{
private:
public:
    void write_date_time();
};

extern Syslog syslog;

#endif
