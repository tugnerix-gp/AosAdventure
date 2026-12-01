#ifndef MQTT_SERVICE_H_
#define MQTT_SERVICE_H_

#include <PubSubClient.h>
#include <Task.h>

class MQTT_Service  : public Task
{
  protected:
    bool mqtt_client_started = false;

    void connect();
    void run();
    virtual void subscribe() = 0;

  public:

    PubSubClient client;

    MQTT_Service(Client& ethclient);
    void setup();
    void loop();
    void publish(const char* msg, const char* payload);
    virtual void control(byte * payload, unsigned int length) = 0;
    virtual void message(char* app, int device_id, char* msg, byte * payload, unsigned int length) = 0; 
};

#endif
