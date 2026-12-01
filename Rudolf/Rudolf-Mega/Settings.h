/*
 * Settings.h
 *
 *  Created on: 20.10.2022
 *      Author: maik
 */

#ifndef SETTINGS_H_
#define SETTINGS_H_

#include <BasicNetSettings.h>
#include <ClientsNetSettings.h>
#include <GRB_Strip.h>
#include <PixelStrip.h>
#include <Matrix.h>
#include "Rudolf.h"

#define SETTING_SIZE 512


class Settings {
  private:
    int free_settings_mem = 0;

    int read_basic_net(int addr);
    int read_clients_net(int addr);
    int read_app(int addr);

    int write_basic_net(int addr);
    int write_clients_net(int addr);
    int write_app(int addr);

#ifdef USE_GRB
    int read_grb(int addr);
    int write_grb(int addr);
#endif
#ifdef USE_PIXEL
    int read_pixel(int addr);
    int write_pixel(int addr);
#endif
#ifdef USE_MATRIX
    int read_matrix(int addr);
    int write_matrix(int addr);
#endif

    bool sd_write();
    bool sd_read();

    void toJson(Print& print);
    bool fromJson(Stream& input);

  public:
    void setup();

    void print();
    void set_default();
    bool read();
    void write();

    void eeprom_clear();

};

extern Settings settings;

#endif              /* SETTINGS_H_ */
