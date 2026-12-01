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
#include "RudolfAppSettings.h"

void AppSettings::write(struct app_settings *buf)
{
    buf->flags = flags;
    buf->brightness = brightness;
    buf->mode = mode;
    buf->syslog_level = syslog_level;
}

void AppSettings::read(struct app_settings *buf)
{
    flags = buf->flags;
    brightness = buf->brightness;
    mode = buf->mode;
    syslog_level = buf->syslog_level;
}

void AppSettings::print(Print *print)
{
    print->PRINT("APP FLAGS: ");
    print->PRINT_VAR_LN(flags);
    print->PRINT("BRIGHTNESS: ");
    print->PRINT_VAR_LN(brightness);
    print->PRINT("MODE: ");
    print->PRINT_VAR_LN(mode);
    print->PRINT("SYSLOG LEVEL: ");
    print->PRINT_VAR_LN(syslog_level);
}

void AppSettings::set_default()
{
    flags = 0;
    brightness = 100;
    mode = 0;
    syslog_level = SYS_LL_WARN;
}

void AppSettings::toJson(JsonObject root)
{
    JsonObject obj = root.createNestedObject(F("app"));
    obj[F("flags")] = String(flags); 
    obj[F("brightness")] = String(brightness); 
    obj[F("mode")] = String(mode);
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
        const char *brightness = obj[F("brightness")]; // mqtt_rudolf_id is written as string
        const char *mode = obj[F("mode")]; // written as string !
        const char *syslog_level = obj[F("syslog-level")]; // written as string !
        
        if (flags) this->flags = strtol(flags, 0, 10);
        if (brightness) this->brightness = strtol(brightness, 0, 10);
        if (mode) this->mode = strtol(mode, 0, 10);
        if (syslog_level) this->syslog_level = strtol(syslog_level, 0, 10);
    }
}
