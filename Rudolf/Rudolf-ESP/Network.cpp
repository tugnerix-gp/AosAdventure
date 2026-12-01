//#define DEBUG

#include <ClientsNetSettings.h>
#include "Rudolf-Wifi.h"
#include "Network.h"
#include "Modules.h"

Network network;

void Network::setup()
{
    hostname = APP_NAME "-" + String(clients_net.mqtt_dev_id);
    WIFI_Service::setup();
}

void Network::start()
{
    WIFI_Service::start();
    rudolf.app.brightness = 16;
#ifdef USE_PIXEL            
    pixel_strip1.setBrightness();
#endif
#ifdef USE_MATRIX
    matrix.setBrightness();
#endif
}

void Network::stop()
{
    WIFI_Service::stop();
    rudolf.app.brightness = 8;
#ifdef USE_PIXEL            
    pixel_strip1.setBrightness();
#endif
#ifdef USE_MATRIX
    matrix.setBrightness();
#endif
}
