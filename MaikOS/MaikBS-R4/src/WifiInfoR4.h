#ifndef WIFIINFOR4_H_
#define WIFIINFOR4_H_

#include <MOS_Boards.h>

#ifdef USE_WIFI

#include <WifiInfoHandler.h>

class WifiInfo : public WifiInfoHandler
{
private:
    void listNetworks(Print &ps);
    void printEncryptionType(Print &ps, int thisType);
    void print2Digits(Print &ps, byte thisByte);
    void printMacAddress(Print &ps, byte mac[]);
    
public:
    WifiInfo();
    void scan(Print &ps);
};

extern WifiInfo wifiinfo;


#endif // USE_WIFI

#endif
