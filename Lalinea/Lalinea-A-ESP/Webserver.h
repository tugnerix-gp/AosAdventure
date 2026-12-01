#ifndef WEBSERVER_H_
#define WEBSERVER_H_

#include "Network.h"
#include <MWebserver.h>
#include <WifiWebserver.h>
#include <SDWebserver.h>

#define TCP_HTTP_PORT 80

class AWebserver :
    public MWebserver,
    public WifiWebserver,
    public SDWebserver
{
private:

    bool httpd_started = false;
    
public:
    void setup();
    void loop();
   
};

extern AWebserver webserv;

#endif
