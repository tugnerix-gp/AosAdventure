/*
 *  AppSettings.cpp
 *
 *  Created on: 20.10.2022
 *      Author: maik
 */

//#define DEBUG

#include <DebugPrint.h>
#include "MyAppSettings.h"

#define htohs(x)  x
#define htohl(x)  x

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
    syslog_level = 4;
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





void AppSettings::lfr_default()
{
    lfr.man_speed = 120;
    lfr.lfr_speed = 120;
    lfr.Kp = 90;            // 0 - 255
    lfr.Ki = 30;            // 0 - 255
    lfr.Kd = 50;            // 0 - 255
    lfr.servo_corr = -13;
}

void AppSettings::lfr_print(Print *print)
{
    print->PRINT("MAN Speed: ");
    print->PRINT_VAR_LN(lfr.man_speed);
    print->PRINT("LFR Speed: ");
    print->PRINT_VAR_LN(lfr.lfr_speed);
    print->PRINT("Kp: ");
    print->PRINT_VAR_LN(lfr.Kp);
    print->PRINT("Ki: ");
    print->PRINT_VAR_LN(lfr.Ki);
    print->PRINT("Kd: ");
    print->PRINT_VAR_LN(lfr.Kd);
    print->PRINT("Servo Corr: ");
    print->PRINT_VAR_LN(lfr.servo_corr);
}

void AppSettings::lfr_write(struct lfr_settings_msg *buf)
{
    buf->man_speed = htohs(lfr.man_speed);
    buf->lfr_speed = htohs(lfr.lfr_speed);
    buf->Kp = lfr.Kp;
    buf->Ki = lfr.Ki;
    buf->Kd = lfr.Kd;
    buf->servo_corr = lfr.servo_corr;
}

void AppSettings::lfr_read(struct lfr_settings_msg *buf)
{
    lfr.man_speed = htohs(buf->man_speed);
    lfr.lfr_speed = htohs(buf->lfr_speed);
    lfr.Kp = buf->Kp;
    lfr.Ki = buf->Ki;
    lfr.Kd = buf->Kd;
    lfr.servo_corr = buf->servo_corr;
}
