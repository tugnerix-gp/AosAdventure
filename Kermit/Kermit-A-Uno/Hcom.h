#ifndef HCOM_H_
#define HCOM_H_

#include <HcomHandler.h>
#include <Task.h>

#include "Kermit-Sensor.h"
#include "HcomData.h"

#define HCOM_TOGGLE_RANGE  5

class Hcom : public HcomHandler, public Task
{
private:

    uint8_t toggle = 0;
    void run();
 
public:
    Hcom():Task(TASK_INTERVAL_SENSOR){};  // send sensor values all 10 seconds (5 * 2 sec = HCOM_TOGGLE_RANGE * interval)
    void setup();
    void start();
    void handle_com(uint8_t com);
    void handle_data(uint8_t type, uint8_t *data, uint8_t len);

};

#endif
