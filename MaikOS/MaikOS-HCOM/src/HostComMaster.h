#ifndef HOSTCOM_MASTER_H_
#define HOSTCOM_MASTER_H_

#include "HostComBase.h"

class HostComMaster : public HostComBase
{
private:
    bool busy = false;
    uint8_t timeout_cnt = 0;
    uint8_t retry_cnt = 0;

    void run();

public:
    HostComMaster(Stream *serial, HcomHandler *handler, unsigned long interval = 10L);
    bool request_com(uint8_t com);
    bool request_data(uint8_t type, uint8_t *data, uint8_t len);
    bool is_busy() { return busy; }
};

#endif
