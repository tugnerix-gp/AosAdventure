#ifndef WIFIINFORP2040_H_
#define WIFIINFORP2040_H_

#include <WifiInfoHandler.h>

class WifiInfo : public WifiInfoHandler
{
private:
    
public:
    WifiInfo();
    void scan_init();
    void scan(Print &ps);
};

extern WifiInfo wifiinfo;




#endif
