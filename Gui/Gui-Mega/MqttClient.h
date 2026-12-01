#ifndef MQTT_CLIENT_H_
#define MQTT_CLIENT_H_

#include <MqttService.h>
#include "Network.h"

class MqttClient  : public MQTT_Service
{
private:
    EthernetClient ethClient;
    
    void subscribe();
public:
    MqttClient();
    void control(byte * payload, unsigned int length);
    void message(char* app, int device_id, char* msg, byte * payload, unsigned int length); 
};

extern MqttClient mqttclient;

#endif
