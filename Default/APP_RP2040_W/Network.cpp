//#define DEBUG

#include "Modules.h"

void Network::setup()
{
    hostname = APP_NAME "-" + String(clients_net.mqtt_dev_id);
    WIFI_Service::setup();
}
