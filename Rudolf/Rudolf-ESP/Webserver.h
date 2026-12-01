#ifndef WEBSERVER_H_
#define WEBSERVER_H_

#include <ESP8266WiFi.h>
#include <MWebserver.h>
#include <WifiWebserver.h>
#include <RudolfWebserver.h>
#include <SDWebserver.h>

class AWebserver :
    public MWebserver,
    public WifiWebserver,
    public RudolfWebserver,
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
