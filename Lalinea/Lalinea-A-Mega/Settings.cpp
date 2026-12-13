/*
 * Settings.cpp
 *
 *  Created on: 20.10.2022
 *      Author: maik
 */


#include <EEPROM.h>
#include <CRC.h>
#include "Settings.h"
#include "Moduls.h"


void Settings::setup()
{
    if (false == read()){
        set_default();
        LOGP_LN("Use default Set.");
        // do not write as write  overrides also the set.jsn file!
        // instead try to read set.jsn file!
        // you have to save settings manually!
    }
#ifdef DEBUG_VERSION 
    print();
#endif    
    LOGP("FREE EEPROM: ");
    LOGP_VAR_LN(free_settings_mem);
}

void Settings::print()
{
    appset.lfr_print(&Serial);
}

void Settings::set_default()
{
    appset.lfr_default();
}

bool Settings::read()
{
    int addr = 0;
    unsigned long c;
    struct lfr_settings_msg data;
    EEPROM.get(addr, data);
    addr += sizeof(data);
    appset.lfr_read(&data);
    EEPROM.get(addr, c);
    if (c != crc.eeprom(0, addr)) {
        goto error;
    }
    addr += sizeof(c);
    free_settings_mem = SETTING_SIZE - addr;
    LOGP_LN("EEPROM Set. read CRC ok");
    return true;
error:
    LOGP_LN("E: EEPROM Set. read CRC wrong");
    return false;
}

void Settings::write()
{
    int addr = 0;
    unsigned long c;
    struct lfr_settings_msg data;
    appset.lfr_write(&data);
    EEPROM.put(addr, data);
    addr += sizeof(data);
    c = crc.eeprom(0, addr);
    EEPROM.put(addr, c);
    addr += sizeof(c);
    free_settings_mem = SETTING_SIZE - addr;
    LOGP_LN("EEPROM Set written");
    print();
}


void Settings::eeprom_clear()
{
    LOGP("Clear EEPROM ... ");
    for (unsigned int i = 0 ; i < EEPROM.length() ; i++) {
        EEPROM.write(i, 0);
        MOS_WDT_RESET();
    }
    LOGP_LN("done!");
}
