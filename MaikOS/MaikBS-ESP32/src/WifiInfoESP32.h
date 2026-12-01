#ifndef WIFIINFOESP32_H_
#define WIFIINFOESP32_H_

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
