/*
 * Basic Network Settings.h
 *
 *  Created on: 20.10.2022
 *      Author: maik
 */

#ifndef BASIC_NETWORK_SETTINGS_H_
#define BASIC_NETWORK_SETTINGS_H_

#include <Arduino.h>
#include <ArduinoJson.h>
#include <IPAddress.h>
#include "MACAddress.h"

#define IPADDR_SIZE 4


enum SERVER_FLAGS {
    SERVER_FLAG_DHCP_ON = 0,
    SERVER_FLAG_WEB_ON  = 1,
    SERVER_FLAG_MDNS_ON = 2,
    SERVER_FLAG_TELNET_ON = 3,
    SERVER_FLAG_FTP_ON  = 4,
    SERVER_FLAG_WIFI_MANAGER_ON  = 5
};

struct __attribute__ ((packed)) basic_net
{
    uint8_t ip[IPADDR_SIZE];
    uint8_t netmask[IPADDR_SIZE];
    uint8_t gateway[IPADDR_SIZE];
    uint8_t dns[IPADDR_SIZE];
    uint8_t mac[MAC_SIZE];
    uint8_t flags;
};



class BasicNetSettings
{
private:

public:
    IPAddress ip;
    IPAddress netmask;
    IPAddress gateway;
    IPAddress dns;
    MACAddress mac;
    uint8_t flags;

    void write(struct basic_net *buf);
    void read(struct basic_net *buf);
    void print(Print *print);
    void set_default();
    void toJson(JsonObject root);
    void fromJson(JsonObject root);

};

extern BasicNetSettings basic_net;

#endif    /* BASIC_NETWORK_SETTINGS_H_ */
