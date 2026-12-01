#ifndef AWEBSERVER_H_
#define AWEBSERVER_H_

#include <MWebserver.h>
#include <WifiWebserver.h>
#include <SDWebserver.h>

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
