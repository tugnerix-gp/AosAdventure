/*
 *  AppSettings.cpp
 *
 *  Created on: 20.10.2022
 *      Author: maik
 */

//#define DEBUG

#include <Flags.h>
#include <DebugPrint.h>
#include "GRB_Settings.h"
#include "MaikAP-Rudolf.h"

void GRB_Settings::write(struct grb_settings *buf)
{
    buf->flags = flags;
    buf->green = green.get();
    buf->red = red.get();
    buf->blue = blue.get();
    buf->animation = animation;
    buf->interval = get_interval();
    buf->step = step;
    buf->on_mask = on_mask;
    buf->off_mask = off_mask;
}

void GRB_Settings::read(struct grb_settings *buf)
{
    flags = buf->flags;
    green.set(buf->green);
    red.set(buf->red);
    blue.set(buf->blue);
    animation = buf->animation;
    set_interval(buf->interval);
    step = buf->step;
    on_mask = buf->on_mask;
    off_mask = buf->off_mask;
}

void GRB_Settings::print(Print *print)
{
    print->PRINT("GRB FLAGS: ");
    print->PRINT_VAR_LN(flags);
    print->PRINT("GRB GREEN: ");
    print->PRINT_VAR_LN(green.get());
    print->PRINT("GRB RED: ");
    print->PRINT_VAR_LN(red.get());
    print->PRINT("GRB BLUE: ");
    print->PRINT_VAR_LN(blue.get());
    print->PRINT("GRB ANIMATRION: ");
    print->PRINT_VAR_LN(animation);
    print->PRINT("GRB INTERVAL: ");
    print->PRINT_VAR_LN(get_interval());
    print->PRINT("GRB STEP: ");
    print->PRINT_VAR_LN(step);
    print->PRINT("GRB ON_MASK: ");
    print->PRINT_VAR_LN(on_mask);
    print->PRINT("GRB OFF_MASK: ");
    print->PRINT_VAR_LN(off_mask);
}

void GRB_Settings::set_default()
{
    flags = 0;
    Flags::set(flags, GRB_FLAG_FADE);
    green.set(50);
    red.set(0);
    blue.set(100);
    animation = GRB_ANIM_OFF;
    set_interval(TASK_INTERVAL_GRB);
    step = 16;
    on_mask = 1;
    off_mask = 2;
}

void GRB_Settings::toJson(JsonObject root)
{
    JsonObject obj = root.createNestedObject(F("grb"));
    obj[F("flags")] = String(flags); 
    obj[F("green")] = String(green.get());
    obj[F("red")] = String(red.get());
    obj[F("blue")] = String(blue.get());
    obj[F("anim")] = String(animation);
    obj[F("interval")] = String(get_interval());
    obj[F("step")] = String(step);
    obj[F("on mask")] = String(on_mask);
    obj[F("off mask")] = String(off_mask);
}


void GRB_Settings::fromJson(JsonObject root)
{
    // Fetch values.
    //
    // Most of the time, you can rely on the implicit casts.
    // In other case, you can do doc["time"].as<long>();
    JsonObject obj = root[F("grb")];
    if (obj){
        const char *flags = obj[F("flags")]; // flags ware written as string
        const char *green = obj[F("green")];
        const char *red = obj[F("red")];
        const char *blue = obj[F("blue")];
        const char *anim = obj[F("anim")];
        const char *interval = obj[F("interval")];
        const char *step = obj[F("step")];
        const char *on_mask = obj[F("on mask")];
        const char *off_mask = obj[F("off mask")];
        
        if (flags) this->flags = strtol(flags, 0, 10);
        if (green) this->green.set(strtol(green, 0, 10));
        if (red) this->red.set(strtol(red, 0, 10));
        if (blue) this->blue.set(strtol(blue, 0, 10));
        if (anim) animation = (enum GRB_ANIM)strtol(anim, 0, 10);
        if (interval) set_interval(strtol(interval, 0, 10));
        if (step) this->step = strtol(step, 0, 10);
        if (on_mask) this->on_mask = strtol(on_mask, 0, 10);
        if (off_mask) this->off_mask = strtol(off_mask, 0, 10);
    }
}
