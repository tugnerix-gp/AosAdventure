#ifndef WIFIINFOHANDLER_H_
#define WIFIINFOHANDLER_H_

class WifiInfoHandler
{
private:
public:
    virtual void scan_init();
    virtual void scan(Print &ps) = 0;
    void addCommands();
};

extern WifiInfoHandler *wifiinfohandler;

#endif
