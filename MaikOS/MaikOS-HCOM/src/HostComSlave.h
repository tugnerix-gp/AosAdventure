#ifndef HOSTCOM_SLAVE_H_
#define HOSTCOM_SLAVE_H_

#include "HostComBase.h"

class HostComSlave : public HostComBase
{
private:
    void run();

public:
    HostComSlave(Stream *serial, HcomHandler *handler, unsigned long interval = 10L);
};

#endif
