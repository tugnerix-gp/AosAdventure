/*
 * BasicNetSettings.cpp
 *
 *  Created on: 20.10.2022
 *      Author: maik
 */

//#define DEBUG

#include "IP_Address.h"
#include "BasicNetSettings.h"
#include "DebugPrint.h"
#include "Flags.h"

BasicNetSettings basic_net;

void BasicNetSettings::write(struct basic_net *buf)
{
    IP_Address::write(buf->ip, ip);
    IP_Address::write(buf->netmask, netmask);
    IP_Address::write(buf->gateway, gateway);
    IP_Address::write(buf->dns, dns);
    mac.write(buf->mac);
    buf->flags = flags;
}

void BasicNetSettings::read(struct basic_net *buf)
{
   IP_Address::read(buf->ip, ip);
   IP_Address::read(buf->netmask, netmask);
   IP_Address::read(buf->gateway, gateway);
   IP_Address::read(buf->dns, dns);
   mac.read(buf->mac);
   flags = buf->flags;
}

void BasicNetSettings::print(Print *print)
{
    print->PRINT("SERVER_FLAGS: ");
    print->PRINT_VAR_LN(flags);
    print->PRINT("IP: ");
    print->PRINT_VAR_LN(ip);
    print->PRINT("NETMASK: ");
    print->PRINT_VAR_LN(netmask);
    print->PRINT("GATEWAY: ");
    print->PRINT_VAR_LN(gateway);
    print->PRINT("DNS: ");
    print->PRINT_VAR_LN(dns);
    print->PRINT("MAC: ");
    print->PRINT_VAR_LN(mac.toString(':'));
}

void BasicNetSettings::set_default()
{
    flags = 0;
    Flags::set(flags, SERVER_FLAG_DHCP_ON);
    Flags::set(flags, SERVER_FLAG_WEB_ON);
    //Flags::set(flags, SERVER_FLAG_MDNS_ON);
    ip = IPAddress(192, 168, 178, 250);
    netmask = IPAddress(255, 255, 255, 0);
    gateway = IPAddress(192, 168, 178, 1);
    dns = IPAddress(192, 168, 178, 1);
    mac.fromString(F("00:CA:FE:00:00:00"), ':');
}

void BasicNetSettings::toJson(JsonObject root)
{
    JsonObject obj = root.createNestedObject(F("basic_net"));
    obj[F("flags")] = String(flags);
    obj[F("ip")] = IP_Address::toString(ip); 
    obj[F("netmask")] = IP_Address::toString(netmask); 
    obj[F("gateway")] = IP_Address::toString(gateway); 
    obj[F("dns")] = IP_Address::toString(dns); 
    obj[F("mac")] = mac.toString(':');
}

void BasicNetSettings::fromJson(JsonObject root)
{
    // Fetch values.
    //
    // Most of the time, you can rely on the implicit casts.
    // In other case, you can do doc["time"].as<long>();
    JsonObject obj = root[F("basic_net")];
    if (obj){
        const char *ip = obj[F("ip")];
        const char *netmask = obj[F("netmask")];
        const char *gateway = obj[F("gateway")];
        const char *dns = obj[F("dns")];
        const char *mac = obj[F("mac")];
        const char *flags = obj[F("flags")];   // flags are written as string 
        
        if (flags) this->flags =  strtol(flags, 0, 10);
        if (ip) this->ip.fromString(ip);
        if (netmask) this->netmask.fromString(netmask);
        if (gateway) this->gateway.fromString(gateway);
        if (dns) this->dns.fromString(dns);
        if (mac) this->mac.fromString(mac, ':');
    }
}
