#ifndef NTP_SERVICE_H_
#define NTP_SERVICE_H_

#include <NTPClient.h>
#include <Task.h>
#include <MOS_Boards.h>

#if !(defined BS_NTP_CLIENT) 

class NTP_Service  : public Task
{
  protected:

    NTPClient ntp;
    int i = 0;
    
    void start();
    void run();
    virtual void set_time(unsigned long epoch, bool is_time_set) = 0;

  public:

    bool running = false;
    bool is_time_set = false;

    NTP_Service(UDP& udp);
    void setup();
};

#endif
#endif
