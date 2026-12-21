#ifndef HCOM_H_
#define HCOM_H_

#include "Lalinea-Wifi.h"
#include "HcomHandler.h"
#include "Lalinea_HcomData.h"
#include "Task.h"
#include "EventQueue.h"


enum HCOM_EVENT : uint8_t {
    HCOM_EV_RESET = 1,    // 0 für EVENT_NONE frei bleibt
    HCOM_EV_EEPROM_CLEAR,
    HCOM_EV_START_LFR,    //started automatische Fahrt
    HCOM_EV_STOP_LFR,     // stoppt jede Fahrt
    HCOM_EV_START_MAN,
    HCOM_EV_STOP_MAN,
    HCOM_EV_FORWARD,      // manuell vorwaerts
    HCOM_EV_BACKWARD,     // manuell rueckwaerts
    HCOM_EV_LEFT,         // manuell nach links
    HCOM_EV_RIGHT,        // manuell nach rechts
    HCOM_EV_STOP,
    HCOM_EV_FORWARD_LEFT,
    HCOM_EV_FORWARD_RIGHT,
    HCOM_EV_BACKWARD_LEFT,
    HCOM_EV_BACKWARD_RIGHT,
    HCOM_EV_GET_LFR_SETTINGS,
    HCOM_EV_PUT_LFR_SETTINGS,
    HCOM_EV_SAVE_LFR_SETTINGS
};

enum HCOM_STATE {
    HCOM_STATE_IDLE,
    HCOM_STATE_GET_HW_INFO,
    HCOM_STATE_GET_MEM_INFO,
    HCOM_STATE_GET_SENSOR_VALUES,
    HCOM_STATE_EXEC_EVENT
};

class Hcom : public HcomHandler, public Task, public EventQueue<8>
{
private:
    enum HCOM_STATE state = HCOM_STATE_GET_HW_INFO; 
    unsigned long last_request_time = 0;
  
    void run();

    
public:

    struct sensor_values sensor;
    struct hw_info sysinfo;
    struct mem_info meminfo;
    
    Hcom():Task(TASK_INTERVAL_HCOM_HOST){};
    void setup();
    void handle_com(uint8_t com);
    void handle_data(uint8_t type, uint8_t *data, uint8_t len);
};


#endif
