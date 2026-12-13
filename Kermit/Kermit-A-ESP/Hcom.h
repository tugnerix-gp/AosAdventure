#ifndef HCOM_H_
#define HCOM_H_

#include "Kermit-Wifi.h"
#include "HcomHandler.h"
#include "EventQueue.h"
#include "HcomData.h"

#define INTEGRAL_RANGE 30

enum HCOM_EVENT : uint8_t {
    HCOM_EV_RELAY_ON = 1,   // Startet bei 1, damit 0 für EVENT_NONE frei bleibt
    HCOM_EV_RELAY_OFF,      // automatisch 2
    HCOM_EV_RESET           // automatisch 3
};

enum HCOM_STATE {
    HCOM_STATE_IDLE,
    HCOM_STATE_GET_SENSOR_INFO,
    HCOM_STATE_GET_MEM_INFO,
    HCOM_STATE_GET_SENSOR_VALUES,
    HCOM_STATE_GET_RELAY_STATE,
    HCOM_STATE_EXEC_EVENT
};

class Hcom : public HcomHandler, public Task, public EventQueue<8>
{
private:
    int16_t light_1[INTEGRAL_RANGE];   // x/1024
    int16_t light_2[INTEGRAL_RANGE];   // x/1024
    int16_t rain[INTEGRAL_RANGE];      // x/1024
    int16_t wind[INTEGRAL_RANGE];      // x/1024

    int index = 0;
    bool overflow = false;
    enum HCOM_STATE state = HCOM_STATE_GET_SENSOR_INFO; 
    unsigned long last_request_time = 0;
  
    float calc_altitude(float druck_pa, float echte_seehoehe_m);
    void run();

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

    Hcom():Task(TASK_INTERVAL_SENSOR){};
    void setup();
    void handle_com(uint8_t com);
    void handle_data(uint8_t type, uint8_t *data, uint8_t len);
    float get_pressure_hPa();
    void calc_average();

};


#endif
