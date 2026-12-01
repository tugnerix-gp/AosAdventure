/*
 * Logger.h
 *
 *  Created on: 27.07.2023
 *      Author: maik
 */

#ifndef LOGGER_H_
#define LOGGER_H_

#include <Task.h>
#include "Kermit-Wifi.h"



#define DATA_SAMPLES 6


struct data_values{
    uint8_t hours;
    uint8_t minutes;
    float temperature;
    float pressure;
    float altitude;
    float humidity;
    float temperature_2;
    uint16_t light_1;
    uint16_t light_2;
    uint16_t rain;
    uint16_t wind;
};

class Logger : public Task
{
private:
    int8_t log_day;
    int8_t log_month;
    int16_t log_year;

    int index = 0;
    
    struct data_values data[DATA_SAMPLES];

    void write();
    void write_header(Print * pr);
    void write_data(Print * pr);

    void run();
    
public:
    Logger():Task(TASK_INTERVAL_LOGGER){};
    void setup();

};

#endif
