#ifndef WEBSERVER_H_
#define WEBSERVER_H_

#include "Network.h"
#include <Print.h>
#include <MWebserver.h>
#include <WifiWebserver.h>
#include <KermitWebserver.h>
#include <SDWebserver.h>

#define HTTPD_PORT 80

class AWebserver :
    public MWebserver,
    public WifiWebserver,
    public KermitWebserver,
    public SDWebserver
{
private:

    bool httpd_started = false;

public:
 
    void setup();
    void loop();
    void drawGraph(String &out, bool sdcard_mounted);

};

extern AWebserver webserver;

#endif
