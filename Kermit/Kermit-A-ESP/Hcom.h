#ifndef HCOM_H_
#define HCOM_H_

#include "Kermit-Wifi.h"
#include "HcomHandler.h"
#include "HcomData.h"

#define INTEGRAL_RANGE 30

class Hcom : public HcomHandler
{
private:
    int16_t light_1[INTEGRAL_RANGE];   // x/1024
    int16_t light_2[INTEGRAL_RANGE];   // x/1024
    int16_t rain[INTEGRAL_RANGE];      // x/1024
    int16_t wind[INTEGRAL_RANGE];      // x/1024

    int index = 0;
    bool overflow = false;
    
    float calcAltitude(float seaLevelPressure);
    void calc_altitude();

public:
    int16_t average_light_1;   // x/1024
    int16_t average_light_2;   // x/1024
    int16_t average_rain;      // x/1024
    int16_t average_wind;      // x/1024
    int16_t max_wind;      // x/1024

    float altitude; // m

    struct sensor_values sensor;
    struct sensor_info sysinfo;
    struct mem_info meminfo;

    void start();
    void handle_com(uint8_t com);
    void handle_data(uint8_t type, uint8_t *data, uint8_t len);
    float get_pressure_hPa();
    void calc_average();

};


#endif
