#include "MaikOS_NET.h"

MaikOS_NET maik_net;

void MaikOS_NET::setup(NET_Service *net_service, MQTT_Service *mqtt_service)
{
    this->net_service = net_service;
    this->mqtt_service = mqtt_service;
}


