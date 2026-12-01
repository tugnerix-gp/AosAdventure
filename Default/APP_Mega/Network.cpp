//#define DEBUG

#include <ClientsNetSettings.h>
#include "Application.h"
#include "Network.h"

Network network;

void Network::setup()
{
    Ethernet.init(CS_ETHERNET);  // Most Arduino shields: Pin 10
    hostname = APP_NAME "-" + String(clients_net.mqtt_dev_id);
    connect();
}
