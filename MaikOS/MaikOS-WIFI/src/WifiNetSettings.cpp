/*
 *  WifiNetSettings.cpp
 *
 *  Created on: 20.10.2022
 *      Author: maik
 */

//#define DEBUG

#include "WifiNetSettings.h"
#include <Arduino.h>
#include <SimpleSerialShell.h>
#include "DebugPrint.h"

WifiNetSettings wifi_net;



static int wifi_ssid(int argc, char **argv) {
    if (argc == 2) {
        wifi_net.set_ssid(String(argv[1]));
    }
    shell.PRINT_VAR_LN(wifi_net.ssid);
    return 0;
}

static int wifi_key(int argc, char **argv) {
    if (argc == 2) {
        wifi_net.set_password(String(argv[1]));
    }
    shell.PRINT_VAR_LN(wifi_net.password);
    return 0;
}


void WifiNetSettings::write(struct wifi_net *buf)
{
    memcpy(buf->ssid, ssid, sizeof (ssid));
    memcpy(buf->password, password, sizeof (password));
    buf->flags = flags;
    buf->hour_off = hour_off;
    buf->minute_off = minute_off;
    buf->hour_on = hour_on;
    buf->minute_on = minute_on;
}

void WifiNetSettings::read(struct wifi_net *buf)
{
    memcpy(ssid, buf->ssid, sizeof (ssid));
    memcpy(password, buf->password, sizeof (password));
    flags = buf->flags;
    hour_off = buf->hour_off;
    minute_off = buf->minute_off;
    hour_on = buf->hour_on;
    minute_on = buf->minute_on;
}

void WifiNetSettings::print(Print *print)
{
    print->PRINT("SSID: ");
    print->PRINT_VAR_LN(ssid);

    print->PRINT("PASSWORD: ");
    print->PRINT_VAR_LN(password);

    print->PRINT("WIFI FLAGS: ");
    print->PRINT_VAR_LN(flags);

    print->PRINT("HOUR OFF: ");
    print->PRINT_VAR_LN(hour_off);
    
    print->PRINT("MINUTE OFF: ");
    print->PRINT_VAR_LN(minute_off);
    
    print->PRINT("HOUR ON: ");
    print->PRINT_VAR_LN(hour_on);
    
    print->PRINT("MINUTE ON: ");
    print->PRINT_VAR_LN(minute_on);
}

void WifiNetSettings::set_default()
{
    set_ssid(F("my_wifi_ssid"));
    set_password(F("my_wifi_password"));
    flags = 0;
    hour_off = 21;
    minute_off = 0;
    hour_on = 6;
    minute_on = 0;
}

void WifiNetSettings::toJson(JsonObject root)
{
    DEBUGP_LN("write wifi_net to json");
    JsonObject obj = root.createNestedObject(F("wifi_net"));
    obj[F("ssid")] = ssid; 
    obj[F("password")] = password; 
    obj[F("flags")] = String(flags);
    obj[F("hour_off")] = String(hour_off);
    obj[F("min_off")] = String(minute_off);
    obj[F("hour_on")] = String(hour_on);
    obj[F("min_on")] = String(minute_on);
}


void WifiNetSettings::fromJson(JsonObject root)
{
    DEBUGP_LN("read wifi_net from json");
    // Fetch values.
    //
    // Most of the time, you can rely on the implicit casts.
    // In other case, you can do doc["time"].as<long>();
    JsonObject obj = root[F("wifi_net")];

    if (obj) {
        DEBUGP_LN("have wifi_net obj");
        const char *s = obj[F("ssid")];
        const char *p = obj[F("password")];
        const char *fl = obj[F("flags")];
        const char *h_off = obj[F("hour_off")];
        const char *m_off = obj[F("min_off")];
        const char *h_on = obj[F("hour_on")];
        const char *m_on = obj[F("min_on")];

        if (s) {
            DEBUGP("ssid: ");
            DEBUGP_VAR_LN(s);
            set_ssid(s);
        }
        if (p) {
            DEBUGP("password: ");
            DEBUGP_VAR_LN(p);
            set_password(p);
        }
        if (fl) flags = strtol(fl, 0, 10);
        if (h_off) hour_off = strtol(h_off, 0, 10);
        if (m_off) minute_off = strtol(m_off, 0, 10);
        if (h_on) hour_on = strtol(h_on, 0, 10);
        if (m_on) minute_on = strtol(m_on, 0, 10);
    }
}


void WifiNetSettings::set_ssid(String s)
{
    strncpy(ssid, s.c_str(), sizeof(ssid) - 1);
}


void WifiNetSettings::set_password(String p)
{
    strncpy(password, p.c_str(), sizeof(password) - 1);
}


void WifiNetSettings::addCommands()
{
    shell.addCommand(F("wifissid"),wifi_ssid);
    shell.addCommand(F("wifikey"),wifi_key);
}
