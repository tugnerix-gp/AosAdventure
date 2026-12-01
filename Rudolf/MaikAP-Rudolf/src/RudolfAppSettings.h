/*
 * Application Settings.h
 *
 *  Created on: 20.10.2022
 *      Author: maik
 */

#ifndef RUDOLF_APPLICATION_SETTINGS_H_
#define RUDOLF_APPLICATION_SETTINGS_H_

#include <Arduino.h>
#include <ArduinoJson.h>


enum APP_FLAGS {
    APP_FLAG_MODE_CYCLE = 0,
};


struct __attribute__ ((packed))  app_settings
{
    uint8_t flags;
    uint8_t brightness;
    uint8_t mode;
    uint8_t syslog_level;
};


class AppSettings
{
private:
public:
    uint8_t flags = 0;
    uint8_t brightness = 100;
    uint8_t mode = 0;
    uint8_t syslog_level;

    void write(struct app_settings *buf);
    void read(struct app_settings *buf);
    void print(Print *print);
    void set_default();
    void toJson(JsonObject root);
    void fromJson(JsonObject root);
};


#endif
