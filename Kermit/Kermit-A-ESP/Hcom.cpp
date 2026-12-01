//#define DEBUG

#include <string.h>
#include "Modules.h"

float Hcom::get_pressure_hPa()
{
    return sensor.pressure / 100;
}

float Hcom::calcAltitude(float seaLevelPressure) {
    float altitude = 44330.0 * (1.0 - pow(sensor.pressure / seaLevelPressure, 0.1903));

    return altitude;
}

void Hcom::calc_altitude()
{

    /*
      To specify a more accurate altitude, enter the correct mean sea level
      pressure level.  For example, if the current pressure level is 1019.00 hPa
      enter 101900 since we include two decimal places in the integer value。
      0m Seehöhe entspricht  1013.25 hPa
    */
    altitude = calcAltitude((float) (((double) 101325) *
                                     pow(1 - 6.5 * settings.app.altitude / 288150, 5.255)));
    
    //atm = pressure / 101325;
}

void Hcom::calc_average()
{
    long sum_light_1 = 0;
    long sum_light_2 = 0;
    long sum_rain = 0;
    long sum_wind = 0;
    int max = (overflow == true) ? INTEGRAL_RANGE : index;
    max_wind = 0;
    overflow = false;
    index = 0;
    for(int i = 0; i < max; ++i)
    {
        sum_light_1 += light_1[i];
        sum_light_2 += light_2[i];
        sum_rain += rain[i];
        sum_wind += wind[i];
        if (wind[i] > max_wind) max_wind = wind[i];
    }
    average_light_1 = sum_light_1 / max;
    average_light_2 = sum_light_2 / max;
    average_rain = sum_rain / max;
    average_wind = sum_wind / max;
}

void Hcom::start()
{
    relay.sync();
}

void Hcom::handle_com(uint8_t com)
{
    DEBUGP("Com:");
    DEBUGP_VAR_LN(com);
}


void Hcom::handle_data(uint8_t type, uint8_t *data, uint8_t len)
{
    DEBUGP("Data/");
    DEBUGP_VAR(type);
    DEBUGP(":");
#ifdef DEBUG_PRINT
    for (int i = 0; i < len; ++i){
        char c = data[i];
        DEBUGP_VAR(isprint(c) ? c : '?');
    }
#endif
    DEBUGP_LN("");
    switch (type){
    case HCOM_DATA_SENSOR_INFO:
    {
        struct sensor_info_msg *msg;
        if (len == sizeof(struct sensor_info_msg)){
            msg = ((struct sensor_info_msg*)data);
            strncpy(sysinfo.version, msg->version, sizeof(sysinfo.version)-1 );
            strncpy(sysinfo.hardware, msg->hardware, sizeof(sysinfo.hardware)-1 );
        } else {
            DEBUGP_LN("inval len");
        }
        break;
    }
    case HCOM_DATA_MEM_INFO:
    {
        struct mem_info_msg *msg;
        if (len == sizeof(struct mem_info_msg)){
            msg = ((struct mem_info_msg*)data);
            meminfo.free_stack = htohs(msg->free_stack);
        } else {
            DEBUGP_LN("inval len");
        }
        break;
    }
    case HCOM_DATA_SENSOR_VALUES:
    {
        DEBUGP_LN("Sensor values:");
        struct sensor_values_msg *msg;
        if (len == sizeof(struct sensor_values_msg)){
            msg = ((struct sensor_values_msg*)data);
            sensor.temperature_1 = htohl(msg->temperature_1);
            sensor.pressure = htohl(msg->pressure);
            sensor.temperature_2 = htohl(msg->temperature_2);
            sensor.humidity = htohl(msg->humidity);
            sensor.light_1 = htohs(msg->light_1);
            sensor.light_2 = htohs(msg->light_2);
            sensor.rain = htohs(msg->rain);
            sensor.wind = htohs(msg->wind);
            light_1[index] = sensor.light_1;
            light_2[index] = sensor.light_2;
            rain[index] = sensor.rain;
            wind[index] = sensor.wind;
            ++index;
            if (index >= INTEGRAL_RANGE){
                index = 0;
                overflow = true;
            }
            calc_altitude();
        } else {
            DEBUGP_LN("inval len");
        }
        break;
    }
    default:
        break;
    }
}

