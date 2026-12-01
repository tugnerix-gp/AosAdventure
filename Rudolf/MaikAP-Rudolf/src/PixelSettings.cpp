/*
 *  AppSettings.cpp
 *
 *  Created on: 20.10.2022
 *      Author: maik
 */

//#define DEBUG

#include <Flags.h>
#include <DebugPrint.h>
#include "PixelSettings.h"
#include "MaikAP-Rudolf.h"

void PixelSettings::write(struct pixel_settings *buf)
{
    buf->flags = flags;
    buf->green = green;
    buf->red = red;
    buf->blue = blue;
    buf->animation = anim;
    buf->interval = get_interval();
    buf->step = step;
    buf->on_mask = on_mask;
    buf->off_mask = off_mask;
}

void PixelSettings::read(struct pixel_settings *buf)
{
    flags = buf->flags;
    green = buf->green;
    red = buf->red;
    blue = buf->blue;
    anim = buf->animation;
    set_interval(buf->interval);
    step = buf->step;
    on_mask = buf->on_mask;
    off_mask = buf->off_mask;
}

void PixelSettings::print(Print *print)
{
    print->PRINT("PIXEL FLAGS: ");
    print->PRINT_VAR_LN(flags);
    print->PRINT("PIXEL GREEN: ");
    print->PRINT_VAR_LN(green);
    print->PRINT("PIXEL RED: ");
    print->PRINT_VAR_LN(red);
    print->PRINT("PIXEL BLUE: ");
    print->PRINT_VAR_LN(blue);
    print->PRINT("PIXEL ANIMATRION: ");
    print->PRINT_VAR_LN(anim);
    print->PRINT("PIXEL INTERVAL: ");
    print->PRINT_VAR_LN(get_interval());
    print->PRINT("PIXEL STEP: ");
    print->PRINT_VAR_LN(step);
    print->PRINT("PIXEL ON_MASK: ");
    print->PRINT_VAR_LN(on_mask);
    print->PRINT("PIXEL OFF_MASK: ");
    print->PRINT_VAR_LN(off_mask);
}

void PixelSettings::set_default()
{
    flags = 0;
    Flags::set(flags, PIXEL_FLAG_FADE);
    green = 50;
    red = 0;
    blue = 100;
    anim = PIXEL_ANIM_OFF;
    set_interval(TASK_INTERVAL_PIXEL);
    step = 16;
    on_mask = 1;
    off_mask = 2;
}

void PixelSettings::toJson(JsonObject root)
{
    JsonObject obj = root.createNestedObject(F("pixel"));
    obj[F("flags")] = String(flags); 
    obj[F("green")] = String(green);
    obj[F("red")] = String(red);
    obj[F("blue")] = String(blue);
    obj[F("anim")] = String(anim);
    obj[F("interval")] = String(get_interval());
    obj[F("step")] = String(step);
    obj[F("on mask")] = String(on_mask);
    obj[F("off mask")] = String(off_mask);
}


void PixelSettings::fromJson(JsonObject root)
{
    // Fetch values.
    //
    // Most of the time, you can rely on the implicit casts.
    // In other case, you can do doc["time"].as<long>();
    JsonObject obj = root[F("pixel")];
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
        if (green) this->green = strtol(green, 0, 10);
        if (red) this->red = strtol(red, 0, 10);
        if (blue) this->blue = strtol(blue, 0, 10);
        if (anim) this->anim = (enum PIXEL_ANIM)strtol(anim, 0, 10);
        if (interval) set_interval(strtol(interval, 0, 10));
        if (step) this->step = strtol(step, 0, 10);
        if (on_mask) this->on_mask = strtol(on_mask, 0, 10);
        if (off_mask) this->off_mask = strtol(off_mask, 0, 10);
    }
}
