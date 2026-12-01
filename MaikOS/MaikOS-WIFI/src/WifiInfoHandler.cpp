
#include <Arduino.h>
#include <SimpleSerialShell.h>
#include "WifiInfoHandler.h"

WifiInfoHandler *wifiinfohandler = NULL;

static int wifi_scan(int argc, char **argv) {
    if (wifiinfohandler) wifiinfohandler->scan(shell);
    return 0;
}

void WifiInfoHandler::scan_init()
{
}

void WifiInfoHandler::addCommands()
{
    shell.addCommand(F("wifiscan"),wifi_scan);
}
