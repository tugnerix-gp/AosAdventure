/*
 * Application Settings.h
 *
 *  Created on: 20.10.2022
 *      Author: maik
 */

#ifndef MATRIX_SETTINGS_H_
#define MATRIX_SETTINGS_H_

#include <Arduino.h>
#include <ArduinoJson.h>


#define MATRIX_MSG_COUNT 10


struct __attribute__ ((packed))  matrix_settings
{
    uint8_t red[MATRIX_MSG_COUNT];
    uint8_t green[MATRIX_MSG_COUNT];
    uint8_t blue[MATRIX_MSG_COUNT];
    uint8_t bg_red[MATRIX_MSG_COUNT];
    uint8_t bg_green[MATRIX_MSG_COUNT];
    uint8_t bg_blue[MATRIX_MSG_COUNT];
    long interval;
};


class MatrixSettings
{
private:
    void print_color(Print *print, uint8_t color[]);
    void toJson_color(JsonObject root, const __FlashStringHelper* name, uint8_t color[]);
    void fromJson_color(JsonObject root, const __FlashStringHelper* name, uint8_t color[]);

public:
    uint8_t red[MATRIX_MSG_COUNT];
    uint8_t green[MATRIX_MSG_COUNT];
    uint8_t blue[MATRIX_MSG_COUNT];

    uint8_t bg_red[MATRIX_MSG_COUNT];
    uint8_t bg_green[MATRIX_MSG_COUNT];
    uint8_t bg_blue[MATRIX_MSG_COUNT];

    virtual void set_interval(long i) = 0;
    virtual long get_interval() = 0;

    void write(struct matrix_settings *buf);
    void read(struct matrix_settings *buf);
    void print(Print *print);
    void set_default();
    void toJson(JsonObject root);
    void fromJson(JsonObject root);
};


#endif
