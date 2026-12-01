/*
 *  AppSettings.cpp
 *
 *  Created on: 20.10.2022
 *      Author: maik
 */

//#define DEBUG

#include <Flags.h>
#include <DebugPrint.h>
#include <MSyslog.h>
#include "KermitAppSettings.h"


void AppSettings::write(struct app_settings *buf)
{
    buf->flags = flags;
    buf->altitude = altitude;
    buf->syslog_level = syslog_level;
}

void AppSettings::read(struct app_settings *buf)
{
    flags = buf->flags;
    altitude = buf->altitude;
    syslog_level = buf->syslog_level;
}

void AppSettings::print(Print *print)
{
    print->PRINT("APP FLAGS: ");
    print->PRINT_VAR_LN(flags);
    print->PRINT("ALTITUDE: ");
    print->PRINT_VAR_LN(altitude);
    print->PRINT("SYSLOG LEVEL: ");
    print->PRINT_VAR_LN(syslog_level);
}

void AppSettings::set_default()
{
    flags = 0;
    Flags::set(flags, APP_FLAG_DISPLAY_ON);
    altitude = 0;
    syslog_level = SYS_LL_WARN;
}

void AppSettings::toJson(JsonObject root)
{
    JsonObject obj = root.createNestedObject(F("app"));
    obj[F("flags")] = String(flags); 
    obj[F("altitude")] = String(altitude);
    obj[F("syslog-level")] = String(syslog_level);
}


void AppSettings::fromJson(JsonObject root)
{
    // Fetch values.
    //
    // Most of the time, you can rely on the implicit casts.
    // In other case, you can do doc["time"].as<long>();
    JsonObject obj = root[F("app")];
    if (obj){
        const char *flags = obj[F("flags")]; // flags ware written as string
        const char *altitude = obj[F("altitude")]; // written as string !
        const char *syslog_level = obj[F("syslog_level")]; // written as string !
        
        if (flags) this->flags = strtol(flags, 0, 10);
        if (altitude) this->altitude = strtol(altitude, 0, 10);
        if (syslog_level) this->syslog_level = strtol(syslog_level, 0, 10);
    }
}
