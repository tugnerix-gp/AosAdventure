//#define DEBUG

#include "Modules.h"

void Network::setup()
{
    hostname = APP_NAME "-" + String(clients_net.mqtt_dev_id);
    WIFI_Service::setup();
}

bool Network::check_off_time()
{
    char buf[32];
    struct tm tm = mosrtc.getDateTime();
    if (tm.tm_hour == wifi_net.hour_off &&
        tm.tm_min == wifi_net.minute_off){
        return true;
    }
    return false;
}

bool Network::check_on_time()
{
    char buf[32];
    struct tm tm = mosrtc.getDateTime();
    if (tm.tm_hour == wifi_net.hour_on &&
        tm.tm_min == wifi_net.minute_on){
        return true;
    }
    return false;
}
