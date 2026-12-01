#ifndef WIFIWEBSERVER_H_
#define WIFIWEBSERVER_H_

#include <DebugPrint.h>

class WifiWebserver
{
public:
    void print_wifi(Print &client);
    void print_wifi_scan(Print &client);
    bool handle_wifi(String &param, String &value);
};

#endif
