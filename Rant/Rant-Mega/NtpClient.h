#ifndef NTPCLIENT_H_
#define NTPCLIENT_H_

#include <NtpService.h>
#include "Network.h"

class NtpClient  : public NTP_Service
{
  private:
    EthernetUDP udp;

    void set_time(unsigned long epoch, bool is_time_set);

  public:
    NtpClient():NTP_Service(udp){};
};

extern NtpClient ntpclient;


#endif
