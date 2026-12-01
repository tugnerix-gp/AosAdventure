/*
 * Application Settings.h
 *
 *  Created on: 20.10.2022
 *      Author: maik
 */

#ifndef LALINEA_APPLICATION_SETTINGS_H_
#define LALINEA_APPLICATION_SETTINGS_H_

#include <Arduino.h>
#include <ArduinoJson.h>

struct __attribute__ ((packed)) app_settings{
    uint8_t syslog_level;
};

struct __attribute__ ((packed)) lfr_settings_msg{
    int16_t man_speed;
    int16_t lfr_speed;
    int8_t Kp;
    int8_t Ki;
    int8_t Kd;
    int8_t servo_corr;
};

struct lfr_settings{
    int16_t man_speed;
    int16_t lfr_speed;
    int8_t Kp;
    int8_t Ki;
    int8_t Kd;
    int8_t servo_corr;
};



class AppSettings
{
private:
public:
    struct lfr_settings lfr;
    uint8_t syslog_level;

    void write(struct app_settings *buf);
    void read(struct app_settings *buf);
    void print(Print *print);
    void set_default();
    void toJson(JsonObject root);
    void fromJson(JsonObject root);

    void lfr_default();
    void lfr_print(Print *print);
    void lfr_write(struct lfr_settings_msg *buf);
    void lfr_read(struct lfr_settings_msg *buf);

};

#endif
