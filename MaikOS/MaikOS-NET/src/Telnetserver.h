#ifndef TELNETSERVER_H_
#define TELNETSERVER_H_

#include <MOS_Boards.h>

#if (defined USE_ETHERNET)
#include "EthService.h"
#elif (defined MOS_ESP)
#include "WifiServiceESP.h"
#elif (defined MOS_ESP32)
#include "WifiServiceESP32.h"
#elif (defined MOS_RP2040)
#include "WifiServiceRP2040.h"
#elif (defined MOS_R4)
#include "WifiServiceR4.h"
#else
#error Architecture not supported! 
#endif


 // Telnet listens on port 23
#define TCP_TELNET_PORT 23

class Telnetserver
{
private:
#if (defined USE_ETHERNET)
    EthernetServer server;
#elif (defined USE_WIFI)
    WiFiServer server;
#endif
    bool server_started = false;
    
    void addCommands();
    void handleClient();

public:
    Telnetserver();
    void setup();
    void loop();
};


#endif
