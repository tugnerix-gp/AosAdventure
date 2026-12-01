/*
 * Wifi Network Settings.h
 *
 *  Created on: 20.10.2022
 *      Author: maik
 */

#ifndef WIFI_NETWORK_SETTINGS_H_
#define WIFI_NETWORK_SETTINGS_H_

#include <Arduino.h>
#include <ArduinoJson.h>

#define SSID_SIZE 32
#define PASSWORD_SIZE 32

enum WIFI_FLAGS {
    WIFI_FLAG_TIMED_OFF_ON = 0
};

struct __attribute__ ((packed)) wifi_net
{
    uint8_t ssid[SSID_SIZE];
    uint8_t password[PASSWORD_SIZE];
    uint8_t flags;
    uint8_t hour_off;
    uint8_t minute_off;
    uint8_t hour_on;
    uint8_t minute_on;
};


class WifiNetSettings
{
private:
public:
    char ssid[SSID_SIZE];
    char password[PASSWORD_SIZE];
    uint8_t flags;
    uint8_t hour_off;
    uint8_t minute_off;
    uint8_t hour_on;
    uint8_t minute_on;

    void write(struct wifi_net *buf);
    void read(struct wifi_net *buf);
    void print(Print *print);
    void set_default();
    void toJson(JsonObject root);
    void fromJson(JsonObject root);
    
    void set_ssid(String s);
    void set_password(String p);
    void addCommands();

};

extern WifiNetSettings wifi_net;

#endif    /* WIFI_NETWORK_SETTINGS_H_ */
