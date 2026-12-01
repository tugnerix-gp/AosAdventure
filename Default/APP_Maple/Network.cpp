//#define DEBUG

#include "Modules.h"

void Network::setup()
{
    Ethernet.init(CS_ETHERNET);  // Most Arduino shields: Pin 10
    hostname = APP_NAME "-" + String(clients_net.mqtt_dev_id);
    delay(100); // wait for ethernet chip to initialize!
    connect();
}
