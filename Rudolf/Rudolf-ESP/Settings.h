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
#include <WifiNetSettings.h>
#include <RudolfAppSettings.h>
#include <PixelSettings.h>
#include <MatrixSettings.h>
#include "Rudolf-Wifi.h"


#define EEPROM_SIZE 512

class Settings {
  private:
    int free_settings_mem = 0;

    int read_wifi_net(int addr);
    int read_basic_net(int addr);
    int read_clients_net(int addr);
    int read_app(int addr);
    int read_pixel(int addr);
    int read_matrix(int addr);

    int write_wifi_net(int addr);
    int write_basic_net(int addr);
    int write_clients_net(int addr);
    int write_app(int addr);
    int write_pixel(int addr);
    int write_matrix(int addr);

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

#endif       /* SETTINGS_H_ */
