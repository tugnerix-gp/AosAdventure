/*
 * Settings.h
 *
 *  Created on: 20.10.2022
 *      Author: maik
 */

#ifndef SETTINGS_H_
#define SETTINGS_H_

#include "Lalinea.h"
#include "Lalinea_HcomData.h"

#define SETTING_SIZE 256

class Settings
{
private:

public:
    int free_settings_mem = 0;
    
    void setup();

    void print();
    void set_default();
    bool read();
    void write();
    void eeprom_clear();

};



#endif /* SETTINGS_H_ */
