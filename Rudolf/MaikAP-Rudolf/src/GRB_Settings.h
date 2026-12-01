/*
 * Application Settings.h
 *
 *  Created on: 20.10.2022
 *      Author: maik
 */

#ifndef GRB_SETTINGS_H_
#define GRB_SETTINGS_H_

#include <Arduino.h>
#include <ArduinoJson.h>
#include "GRB_StripColor.h"

enum GRB_ANIM {
    GRB_ANIM_OFF,
    GRB_ANIM_BLINK,
    GRB_ANIM_CYCLE,
    GRB_ANIM_RAND
};

enum GRB_FLAGS {
    GRB_FLAG_FADE
};


struct __attribute__ ((packed))  grb_settings
{
    uint8_t flags;
    uint8_t green;
    uint8_t red;
    uint8_t blue;
    enum GRB_ANIM animation;
    long interval;
    uint8_t step;
    uint8_t on_mask;
    uint8_t off_mask;
};


class GRB_Settings
{
private:
public:
    GRB_StripColor green;
    GRB_StripColor red;
    GRB_StripColor blue;

    uint8_t flags;
    enum GRB_ANIM animation;
    uint8_t step;
    uint8_t on_mask;
    uint8_t off_mask;

    virtual void set_interval(long i) = 0;
    virtual long get_interval() = 0;

    void write(struct grb_settings *buf);
    void read(struct grb_settings *buf);
    void print(Print *print);
    void set_default();
    void toJson(JsonObject root);
    void fromJson(JsonObject root);
};


#endif
