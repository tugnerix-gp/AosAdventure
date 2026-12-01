/*
 * Application Settings.h
 *
 *  Created on: 20.10.2022
 *      Author: maik
 */

#ifndef KERMIT_APPLICATION_SETTINGS_H_
#define KERMIT_APPLICATION_SETTINGS_H_

#include <Arduino.h>
#include <ArduinoJson.h>


enum APP_FLAGS {
    APP_FLAG_DISPLAY_ON = 0,
};


struct __attribute__ ((packed))  app_settings
{
    int16_t altitude;
    uint8_t flags;
    uint8_t syslog_level;
};


class AppSettings
{
private:
public:
    int16_t altitude;
    uint8_t flags;
    uint8_t syslog_level;

    void write(struct app_settings *buf);
    void read(struct app_settings *buf);
    void print(Print *print);
    void set_default();
    void toJson(JsonObject root);
    void fromJson(JsonObject root);
};


#endif
