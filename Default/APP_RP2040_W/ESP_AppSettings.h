/*
 * Application Settings.h
 *
 *  Created on: 20.10.2022
 *      Author: maik
 */

#ifndef ESP_APPLICATION_SETTINGS_H_
#define ESP_APPLICATION_SETTINGS_H_

#include <Arduino.h>
#include <ArduinoJson.h>


struct __attribute__ ((packed))  app_settings
{
    uint8_t syslog_level;
};


class AppSettings
{
private:
public:
    uint8_t syslog_level;

    void write(struct app_settings *buf);
    void read(struct app_settings *buf);
    void print(Print *print);
    void set_default();
    void toJson(JsonObject root);
    void fromJson(JsonObject root);
};


#endif
