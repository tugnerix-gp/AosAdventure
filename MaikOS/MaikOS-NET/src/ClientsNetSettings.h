/*
 * Clients Network Settings.h
 *
 *  Created on: 20.10.2022
 *      Author: maik
 */

#ifndef CLIENTS_NETWORK_SETTINGS_H_
#define CLIENTS_NETWORK_SETTINGS_H_

#include <Arduino.h>
#include <ArduinoJson.h>
#include <IPAddress.h>
#include <Options.h>
#include "BasicNetSettings.h"

#define URL_SIZE 32
#define MQTT_DOMAIN_SIZE 16

enum CLIENT_FLAGS {
    CLIENT_FLAG_NTP_ON =  0,
    CLIENT_FLAG_NTP_URL =  1,
    CLIENT_FLAG_MQTT_ON = 2,
    CLIENT_FLAG_MQTT_URL = 3
};


struct __attribute__ ((packed)) clients_net
{
    uint8_t server_ip[IPADDR_SIZE];
    uint8_t ntp_server_ip[IPADDR_SIZE];
    uint8_t mqtt_server_ip[IPADDR_SIZE];
#ifdef USE_SERVER_URL
    uint8_t ntp_server_url[URL_SIZE];
    uint8_t mqtt_server_url[URL_SIZE];
#endif
    uint8_t mqtt_domain[MQTT_DOMAIN_SIZE];
    uint16_t mqtt_dev_id;
    uint8_t flags;
};


class ClientsNetSettings
{
private:
public:
    IPAddress server_ip;
    IPAddress ntp_server_ip;
    IPAddress mqtt_server_ip;
#ifdef USE_SERVER_URL
    char ntp_server_url[URL_SIZE];
    char mqtt_server_url[URL_SIZE];
#endif
    char mqtt_domain[MQTT_DOMAIN_SIZE];
    uint16_t mqtt_dev_id;
    uint8_t flags;

    void write(struct clients_net *buf);
    void read(struct clients_net *buf);
    void print(Print *print);
    void set_default();
    void toJson(JsonObject root);
    void fromJson(JsonObject root);
    
#ifdef USE_SERVER_URL
    void set_ntp_server(String url);
    void set_mqtt_server(String url);
#endif
    void set_mqtt_domain(String name);

};

extern ClientsNetSettings clients_net;

#endif    /* CLIENTS_NETWORK_SETTINGS_H_ */
