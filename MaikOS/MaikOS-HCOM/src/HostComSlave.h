#ifndef HOSTCOM_SLAVE_H_
#define HOSTCOM_SLAVE_H_

#include "HostComBase.h"

class HostComSlave : public HostComBase
{
private:
    void run();

public:
    HostComSlave(Stream *serial, HcomHandler *handler, unsigned long interval = 10L);
    bool reply_com(uint8_t com)
    {
        return send_com(com);
    }
    
    bool reply_data(uint8_t type, uint8_t *data, uint8_t len)
    {
        return send_data(type, data, len);
    }

};

#endif
