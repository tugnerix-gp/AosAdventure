/*
 * Settings.h
 *
 *  Created on: 20.10.2022
 *      Author: maik
 */

#ifndef SETTINGS_H_
#define SETTINGS_H_

#include "Application.h"
#include <BasicNetSettings.h>
#include <ClientsNetSettings.h>
#include "AppSettings.h"

class Settings {
  private:
    bool sd_write();
    bool sd_read();

    void toJson(Print& print);
    bool fromJson(Stream& input);

  public:
    AppSettings app;

    void setup();

    void print();
    void set_default();
    bool read();
    void write();

    void eeprom_clear();

};

#endif                          /* SETTINGS_H_ */
