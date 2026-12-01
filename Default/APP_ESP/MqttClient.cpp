#define DEBUG

#include <DebugPrint.h>
#include "MqttClient.h"

MqttClient mqttclient;

MqttClient::MqttClient()
    :
    MQTT_Service(wifiClient)
{
}

void MqttClient::subscribe()
{
}

void MqttClient::control(byte * payload, unsigned int length)
{
    DEBUGP_LN("MQTT control!");
}

void MqttClient::message(char* app, int device_id, char* msg, byte* payload, unsigned int length)
{
    DEBUGP("MQTT Message: ");
    DEBUGP_VAR(app);
    DEBUGP(":");
    DEBUGP_VAR(device_id);
    DEBUGP(",");
    DEBUGP_VAR_LN(msg);
}
