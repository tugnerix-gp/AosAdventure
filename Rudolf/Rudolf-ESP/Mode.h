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

#define MODE_COUNT 10

class Mode
{
private:
    char name[16] = { 0 };

public:
    void setup();
    
    String get_name();
    void set_name(String txt);

    bool write();
    bool read();
    void print();
    void set_default();
    void toJson(Print& print);
    bool fromJson(Stream& input);
    void cycle(int e);
};


#endif
