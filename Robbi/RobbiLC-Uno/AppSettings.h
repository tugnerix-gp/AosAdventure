/*
 * Application Settings.h
 *
 *  Created on: 20.10.2022
 *      Author: maik
 */

#ifndef UNO_APPLICATION_SETTINGS_H_
#define UNO_APPLICATION_SETTINGS_H_

#include <Arduino.h>


struct __attribute__ ((packed))  app_settings
{
    uint8_t dummy;
};


class AppSettings
{
private:
public:
    uint8_t dummy;

    void write(struct app_settings *buf);
    void read(struct app_settings *buf);
    void print(Print *print);
    void set_default();
};


#endif
