#ifndef SYSLOG_H_
#define SYSLOG_H_

#include <MSyslog.h>

class Syslog : public MSyslog
{
private:
public:
    void write_date_time();
};

extern Syslog syslog;

#endif
