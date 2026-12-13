
#define DEBUG

#include <Arduino.h>
#include <Flags.h>
#include <ClientsNetSettings.h>
#include <IP_Address.h>
#include <DebugPrint.h>
#include <SyslogPrint.h>
#include "MaikOS_NET.h"
#include "MqttService.h"

static void data_received(char *topic, byte * payload, unsigned int length)
{
    DEBUGP("MQTT Msg [");
    DEBUGP_VAR(topic);
    DEBUGP("] ");

    for (unsigned int i = 0; i < length; i++) {
        DEBUGP_VAR((char) payload[i]);
    }

    DEBUGP_LN("");
    char *domain;
    char *app;
    int  device_id;
    char *msg;
        
    const char s[2] = "/";
    char *token;

    /* get the first token */
    token = strtok(topic, s);
    if (token != NULL) {
        domain = token;
        DEBUGP("domain = ");
        DEBUGP_VAR_LN(domain);
        if (strcmp(clients_net.mqtt_domain, domain) != 0){
            MOS_ERROR(E_NUM_MQTT_DOMAIN);
            goto end;
        }
    } else
        goto end;
    token = strtok(NULL, s);
    if (token != NULL) {
        app = token;
        DEBUGP("app = ");
        DEBUGP_VAR_LN(app);
        if (strcmp("ctrl", app) == 0) {
            maik_net.mqtt_service->control(payload, length);
            goto end;
        }
    } else
        goto end;
    token = strtok(NULL, s);
    if (token != NULL) {
        DEBUGP("dev_id = ");
        DEBUGP_VAR_LN(token);
        device_id = strtol(token, NULL, 10);
    } else
        goto end;
    token = strtok(NULL, s);
    if (token != NULL) {
        msg = token;
        DEBUGP("msg = ");
        DEBUGP_VAR_LN(msg);
        if (strcmp("ctrl", msg) == 0) {
            maik_net.mqtt_service->control(payload, length);
            goto end;
        }
        maik_net.mqtt_service->message(app, device_id, msg, payload, length); 
    } else
        goto end;

  end:
    return;
}


MQTT_Service::MQTT_Service(Client& ethclient)
    :
    Task(TASK_INTERVAL_MQTT_RECONNECT),
    client(ethclient)
{}


void MQTT_Service::setup()
{
    if (Flags::get(clients_net.flags, CLIENT_FLAG_MQTT_ON)) {
#ifdef USE_SERVER_URL
        if (Flags::get(clients_net.flags, CLIENT_FLAG_MQTT_URL)) {
            client.setServer(clients_net.mqtt_server_url, 1883);   // 1883,(TLS 8883)
            if (SYSLOGP_INFO){
                SYSLOGP("MQTT ON: ");
                SYSLOGP_VAR(clients_net.mqtt_server_url);
                SYSLOGP_END;
            }
        } else {
#endif            
            client.setServer(clients_net.mqtt_server_ip, 1883);
            if (SYSLOGP_INFO){
                SYSLOGP("MQTT ON: ");
                SYSLOGP_VAR(IP_Address::toString(clients_net.mqtt_server_ip).c_str());
                SYSLOGP_END;
            }
#ifdef USE_SERVER_URL
        }
#endif
        client.setCallback(data_received);
        mqtt_client_started = true;
    } else {
        if (SYSLOGP_INFO){
            SYSLOGP("MQTT OFF");
            SYSLOGP_END;
        }
    }
}

void MQTT_Service::connect()
{
    // Attempt to connect
    String client_id;
    client_id = String(clients_net.mqtt_domain) + F("-" APP_NAME "-") + String(clients_net.mqtt_dev_id);
    // if you  have no permanent mqtt server so use debug instead of info for log level
    if (SYSLOGP_DEBUG){
        SYSLOGP("MQTT <- ");
        SYSLOGP_VAR(client_id);
        SYSLOGP_END;
    }
 
    MOS_WDT_RESET();
    bool connected = client.connect(client_id.c_str()); 
    MOS_WDT_RESET();
    if (connected) {
        if (SYSLOGP_INFO){
            SYSLOGP("MQTT -> ");
            SYSLOGP_VAR(client_id);
            SYSLOGP_END;
        }
        // Once connected, publish an announcement...
        // client.publish("outTopic","hello world");
        // ... and resubscribe
        String topic;
        topic = String(clients_net.mqtt_domain) + F("/" APP_NAME "/") +
            String(clients_net.mqtt_dev_id) + F("/ctrl");
        client.subscribe(topic.c_str());
        topic = String(clients_net.mqtt_domain) + F("/" APP_NAME "/0/ctrl");
        client.subscribe(topic.c_str());
        topic = String(clients_net.mqtt_domain) + F("/ctrl");
        client.subscribe(topic.c_str());
        subscribe();
    } else {
        // if you  have no permanent mqtt server so use debug instead of warn for log level
        if (SYSLOGP_DEBUG){
            SYSLOGP("MQTT <- failed, rc = ");
            SYSLOGP_VAR(client.state());
            SYSLOGP_END;
        }
    }
}


void MQTT_Service::run()
{
    if (!client.connected()) {
        connect();
    }
}

void MQTT_Service::loop()
{
    if (maik_net.net_service->link){
        if (mqtt_client_started){
            Task::loop();
            if (client.connected()) {
                client.loop();
            }
        }
    }
}

void MQTT_Service::publish(const char* msg, const char* payload)
{
    if (maik_net.net_service->link){
        if (client.connected()){
            String topic;
            topic = String(clients_net.mqtt_domain) + F("/" APP_NAME "/") +
                String(clients_net.mqtt_dev_id) + F("/") + msg;
            if (client.publish(topic.c_str(), payload) == false){
                MOS_ERROR(E_NUM_MQTT_PUBLISH);
            }
        }
    }
}
