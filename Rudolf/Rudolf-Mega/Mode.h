/*
 * Mode Settings.h
 *
 *  Created on: 20.10.2022
 *      Author: maik
 */

#ifndef RUDOLF_MODE_H_
#define RUDOLF_MODE_H_

#include <Arduino.h>
#include <ArduinoJson.h>
#include "Rudolf.h"

#define MODE_COUNT 10

class Mode
{
private:
    char name[16] = { 0 };
#ifdef USE_GRB
    void write_grb(Print& print);
    bool read_grb(Stream& input);
#endif
#ifdef USE_PIXEL
    void write_pixel(Print& print);
    bool read_pixel(Stream& input);
#endif
#ifdef USE_MATRIX
    void write_matrix(Print& print);
    bool read_matrix(Stream& input);
#endif
public:
    void setup();
    
    String get_name();
    void set_name(String txt);

    bool write();
    bool read();
    void print();
    void set_default();
    void toBin(Print& print);
    bool fromBin(Stream& input);
    void toJson(Print& print);
    bool fromJson(Stream& input);
    void cycle(int e);
};


#endif
