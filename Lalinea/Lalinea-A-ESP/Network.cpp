//#define DEBUG

#include <ClientsNetSettings.h>
#include "Lalinea-Wifi.h"
#include "Network.h"

Network network;

void Network::setup()
{
    hostname = APP_NAME "-" + String(clients_net.mqtt_dev_id);
    WIFI_Service::setup();
}
