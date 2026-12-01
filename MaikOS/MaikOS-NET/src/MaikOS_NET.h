#ifndef MAIK_OS_NET_H_
#define MAIK_OS_NET_H_

#include "NetService.h"
#include "MqttService.h"

class MaikOS_NET
{
private:

public:
    NET_Service *net_service = NULL;
    MQTT_Service *mqtt_service = NULL;
    
    void setup(NET_Service *net_service, MQTT_Service *mqtt_service);
};

extern MaikOS_NET maik_net;

#endif
