/*
 *  AppSettings.cpp
 *
 *  Created on: 20.10.2022
 *      Author: maik
 */

//#define DEBUG

#include <Flags.h>
#include <DebugPrint.h>
#include "MatrixSettings.h"
#include "MaikAP-Rudolf.h"

void MatrixSettings::write(struct matrix_settings *buf)
{
    for (int i = 0; i < MATRIX_MSG_COUNT; ++i) {
        buf->green[i] = green[i];
        buf->red[i] = red[i];
        buf->blue[i] = blue[i];
        buf->bg_green[i] = bg_green[i];
        buf->bg_red[i] = bg_red[i];
        buf->bg_blue[i] = bg_blue[i];
    }
    buf->interval = get_interval();
}

void MatrixSettings::read(struct matrix_settings *buf)
{
    for (int i = 0; i < MATRIX_MSG_COUNT; ++i) {
        green[i] = buf->green[i];
        red[i] = buf->red[i];
        blue[i] = buf->blue[i];
        bg_green[i] = buf->bg_green[i];
        bg_red[i] = buf->bg_red[i];
        bg_blue[i] = buf->bg_blue[i];
    }
    set_interval(buf->interval);
}

void MatrixSettings::print_color(Print *print, uint8_t color[])
{
    for (int i = 0; i < MATRIX_MSG_COUNT; ++i) {
        if (i) print->PRINT(", ");
        print->PRINT_VAR(color[i]);
    }
    print->PRINT("\n");
    
}

void MatrixSettings::print(Print *print)
{
    print->PRINT("MATRIX GREEN: ");
    print_color(print, green);
    print->PRINT("MATRIX RED: ");
    print_color(print, red);
    print->PRINT("MATRIX BLUE: ");
    print_color(print, blue);
    print->PRINT("MATRIX BG_GREEN: ");
    print_color(print, bg_green);
    print->PRINT("MATRIX BG_RED: ");
    print_color(print, bg_red);
    print->PRINT("MATRIX BG_BLUE: ");
    print_color(print, bg_blue);
    print->PRINT("MATRIX INTERVAL: ");
    print->PRINT_VAR_LN(get_interval());
}


void MatrixSettings::set_default()
{
    for (int i = 0; i < MATRIX_MSG_COUNT; ++i) {
        green[i] = 50;
        red[i] = 0;
        blue[i] = 100;
        bg_green[i] = 0;
        bg_red[i] = 0;
        bg_blue[i] = 0;
    }
    set_interval(TASK_INTERVAL_MATRIX);
}

void MatrixSettings::toJson_color(JsonObject root, const __FlashStringHelper* name, uint8_t color[])
{
    JsonArray array = root.createNestedArray(name);
    for (int i = 0; i < MATRIX_MSG_COUNT; ++i) {
        array.add(color[i]);
    }
}

void MatrixSettings::toJson(JsonObject root)
{
    JsonObject obj = root.createNestedObject(F("matrix"));
    toJson_color(obj, F("green"), green);
    toJson_color(obj, F("red"), red);
    toJson_color(obj, F("blue"), blue);
    toJson_color(obj, F("bg_green"), bg_green);
    toJson_color(obj, F("bg_red"), bg_red);
    toJson_color(obj, F("bg_blue"), bg_blue);
    obj[F("interval")] = String(get_interval());
}


void MatrixSettings::fromJson_color(JsonObject root, const __FlashStringHelper* name, uint8_t color[])
{
    JsonArray array = root[name];
    if (array) {
        for (int i = 0; i < MATRIX_MSG_COUNT; ++i) {
            color[i] = array[i];
        }
    }
}

void MatrixSettings::fromJson(JsonObject root)
{
    // Fetch values.
    //
    // Most of the time, you can rely on the implicit casts.
    // In other case, you can do doc["time"].as<long>();
    JsonObject obj = root[F("matrix")];
    if (obj){
        fromJson_color(obj, F("green"), green);
        fromJson_color(obj, F("red"), red);
        fromJson_color(obj, F("blue"), blue);
        fromJson_color(obj, F("bg_green"), bg_green);
        fromJson_color(obj, F("bg_red"), bg_red);
        fromJson_color(obj, F("bg_blue"), bg_blue);

        const char *interval = obj[F("interval")];
        if (interval) set_interval(strtol(interval, 0, 10));
    }
}
