/*
 *  AppSettings.cpp
 *
 *  Created on: 20.10.2022
 *      Author: maik
 */

//#define DEBUG

#include <DebugPrint.h>
#include <MSyslog.h>
#include "ESP_AppSettings.h"

void AppSettings::write(struct app_settings *buf)
{
    buf->syslog_level = syslog_level;
}

void AppSettings::read(struct app_settings *buf)
{
    syslog_level = buf->syslog_level;
}

void AppSettings::print(Print *print)
{
    print->PRINT("SYSLOG LEVEL: ");
    print->PRINT_VAR_LN(syslog_level);
}

void AppSettings::set_default()
{
    syslog_level = SYS_LL_WARN;
}

void AppSettings::toJson(JsonObject root)
{
    JsonObject obj = root.createNestedObject(F("app"));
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
        const char *syslog_level = obj[F("syslog_level")]; // written as string !
        
        if (syslog_level) this->syslog_level = strtol(syslog_level, 0, 10);
    }
}
