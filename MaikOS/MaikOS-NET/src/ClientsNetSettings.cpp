/*
 *  ClientsNetSettings.cpp
 *
 *  Created on: 20.10.2022
 *      Author: maik
 */

//#define DEBUG

#include "Flags.h"
#include "IP_Address.h"
#include "ClientsNetSettings.h"
#include "DebugPrint.h"

ClientsNetSettings clients_net;

void ClientsNetSettings::write(struct clients_net *buf)
{
    IP_Address::write(buf->server_ip, server_ip);
    IP_Address::write(buf->ntp_server_ip, ntp_server_ip);
    IP_Address::write(buf->mqtt_server_ip, mqtt_server_ip);
#ifdef USE_SERVER_URL
    memcpy(buf->ntp_server_url, ntp_server_url, sizeof (ntp_server_url));
    memcpy(buf->mqtt_server_url, mqtt_server_url, sizeof (mqtt_server_url));
#endif
    memcpy(buf->mqtt_domain, mqtt_domain, sizeof (mqtt_domain));
    buf->mqtt_dev_id = mqtt_dev_id;
    buf->flags = flags;
}

void ClientsNetSettings::read(struct clients_net *buf)
{
    IP_Address::read(buf->server_ip, server_ip);
    IP_Address::read(buf->ntp_server_ip, ntp_server_ip);
    IP_Address::read(buf->mqtt_server_ip, mqtt_server_ip);
#ifdef USE_SERVER_URL
    memcpy(ntp_server_url, buf->ntp_server_url, sizeof (ntp_server_url));
    memcpy(mqtt_server_url, buf->mqtt_server_url, sizeof (mqtt_server_url));
#endif
    memcpy(mqtt_domain, buf->mqtt_domain, sizeof (mqtt_domain));
    mqtt_dev_id = buf->mqtt_dev_id;
    flags = buf->flags;
}

void ClientsNetSettings::print(Print *print)
{
    print->PRINT("CLIENTS FLAGS: ");
    print->PRINT_VAR_LN(flags);
    print->PRINT("SERVER IP: ");
    print->PRINT_VAR_LN(server_ip);
    print->PRINT("NTP SERVER IP: ");
    print->PRINT_VAR_LN(ntp_server_ip);
    print->PRINT("MQTT SERVER IP: ");
    print->PRINT_VAR_LN(mqtt_server_ip);
#ifdef USE_SERVER_URL
    print->PRINT("NTP SERVER URL: ");
    print->PRINT_VAR_LN(ntp_server_url);
    print->PRINT("MQTT SERVER URL: ");
    print->PRINT_VAR_LN(mqtt_server_url);
#endif
    print->PRINT("MQTT DOMAIN: ");
    print->PRINT_VAR_LN(mqtt_domain);
    print->PRINT("MQTT DEV ID: ");
    print->PRINT_VAR_LN(mqtt_dev_id);
}

void ClientsNetSettings::set_default()
{
    flags = 0;
    Flags::set(flags, CLIENT_FLAG_NTP_ON);
    server_ip = IPAddress(192, 168, 178, 200);
    ntp_server_ip = IPAddress(192, 168, 178, 1);
    mqtt_server_ip = IPAddress(192, 168, 178, 200);
#ifdef USE_SERVER_URL
    // "pool.ntp.org"
    set_ntp_server(F("pool.ntp.org"));
    // "test.mosquitto.org"
    set_mqtt_server(F("test.mosquitto.org"));
#endif
    set_mqtt_domain(F("domain"));
    mqtt_dev_id = 1;
}

void ClientsNetSettings::toJson(JsonObject root)
{
    JsonObject obj = root.createNestedObject(F("clients_net"));
    obj[F("flags")] = String(flags); 
    obj[F("server_ip")] = IP_Address::toString(server_ip);
    obj[F("ntp_server_ip")] = IP_Address::toString(ntp_server_ip);
    obj[F("mqtt_server_ip")] = IP_Address::toString(mqtt_server_ip);
#ifdef USE_SERVER_URL
    obj[F("ntp_server_url")] = ntp_server_url; 
    obj[F("mqtt_server_url")] = mqtt_server_url; 
#endif
    obj[F("mqtt-domain")] = mqtt_domain; 
    obj[F("mqtt-dev-id")] = String(mqtt_dev_id); 
}


void ClientsNetSettings::fromJson(JsonObject root)
{
    // Fetch values.
    //
    // Most of the time, you can rely on the implicit casts.
    // In other case, you can do doc["time"].as<long>();
    JsonObject obj = root[F("clients_net")];
    if (obj){
        const char *flags = obj[F("flags")]; // flags ware written as string
        const char *server_ip = obj[F("server_ip")];
        const char *ntp_server_ip = obj[F("ntp_server_ip")];
        const char *mqtt_server_ip = obj[F("mqtt_server_ip")];
#ifdef USE_SERVER_URL
        const char *ntp_server_url = obj[F("ntp_server_url")];
        const char *mqtt_server_url = obj[F("mqtt_server_url")];
#endif
        const char *mqtt_domain = obj[F("mqtt-domain")];
        const char *mqtt_dev_id = obj[F("mqtt-dev-id")]; // mqtt_dev_id is written as string
        
        if (flags) this->flags = strtol(flags, 0, 10);
        if (server_ip) this->server_ip.fromString(server_ip);
        if (ntp_server_ip) this->ntp_server_ip.fromString(ntp_server_ip);
        if (mqtt_server_ip) this->mqtt_server_ip.fromString(mqtt_server_ip);
#ifdef USE_SERVER_URL
        if (ntp_server_url) set_ntp_server(ntp_server_url);
        if (mqtt_server_url) set_mqtt_server(mqtt_server_url);
#endif
        if (mqtt_domain) set_mqtt_domain(mqtt_domain);
        if (mqtt_dev_id) this->mqtt_dev_id = strtol(mqtt_dev_id, 0, 10);
    }
}


#ifdef USE_SERVER_URL
void ClientsNetSettings::set_ntp_server(String url)
{
    strncpy(ntp_server_url, url.c_str(), sizeof(ntp_server_url) - 1);
}


void ClientsNetSettings::set_mqtt_server(String url)
{
    strncpy(mqtt_server_url, url.c_str(), sizeof(mqtt_server_url) - 1);
}
#endif
void ClientsNetSettings::set_mqtt_domain(String name)
{
    strncpy(mqtt_domain, name.c_str(), sizeof(mqtt_domain) - 1);
}
