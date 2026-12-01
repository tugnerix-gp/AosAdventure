/*
 * Settings.h
 *
 *  Created on: 20.10.2022
 *      Author: maik
 */

#ifndef SETTINGS_H_
#define SETTINGS_H_

#include "AppSettings.h"

#define SETTING_SIZE 256

class Settings {
  private:
    int read_app(int addr);
    
    int write_app(int addr);

  public:
    int free_settings_mem = 0;

    AppSettings app;

    void setup();

    void print();
    void set_default();
    bool read();
    void write();

    void eeprom_clear();
};

extern Settings settings;

#endif            /* SETTINGS_H_ */
