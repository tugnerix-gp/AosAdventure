/*
 * Application Settings.h
 *
 *  Created on: 20.10.2022
 *      Author: maik
 */

#ifndef PIXEL_SETTINGS_H_
#define PIXEL_SETTINGS_H_

#include <Arduino.h>
#include <ArduinoJson.h>


enum PIXEL_FLAGS {
    PIXEL_FLAG_FADE
};

enum PIXEL_ANIM {
    PIXEL_ANIM_OFF,
    PIXEL_ANIM_RAND,
    PIXEL_ANIM_SNOW,
    PIXEL_ANIM_STARS,
    PIXEL_ANIM_THEATER,
    PIXEL_ANIM_RAINBOW,
    PIXEL_ANIM_THEATER_RAINBOW,
    PIXEL_ANIM_COLORWIPE,
    PIXEL_ANIM_METER
};



struct __attribute__ ((packed))  pixel_settings
{
    uint8_t flags;
    uint8_t green;
    uint8_t red;
    uint8_t blue;
    enum PIXEL_ANIM animation;
    long interval;
    uint8_t step;
    uint8_t on_mask;
    uint8_t off_mask;
};


class PixelSettings
{
private:
public:
    uint8_t green;
    uint8_t red;
    uint8_t blue;

    uint8_t flags;
    enum PIXEL_ANIM anim;
    uint8_t step;
    uint8_t on_mask;
    uint8_t off_mask;

    virtual void set_interval(long i) = 0;
    virtual long get_interval() = 0;

    void write(struct pixel_settings *buf);
    void read(struct pixel_settings *buf);
    void print(Print *print);
    void set_default();
    void toJson(JsonObject root);
    void fromJson(JsonObject root);
};


#endif
