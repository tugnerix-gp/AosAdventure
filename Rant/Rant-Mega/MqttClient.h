#ifndef MQTT_CLIENT_H_
#define MQTT_CLIENT_H_

#include <MqttService.h>
#include "Network.h"

class MqttClient  : public MQTT_Service
{
private:
    EthernetClient ethClient;
    void parse_inside(byte *payload, unsigned int length);
    void parse_outside(byte *payload, unsigned int length);
    
    void subscribe();
public:
    MqttClient();
    void control(byte * payload, unsigned int length);
    void message(char* app, int device_id, char* msg, byte * payload, unsigned int length); 
};

extern MqttClient mqttclient;

#endif
