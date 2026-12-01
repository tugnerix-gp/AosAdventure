#ifndef HCOM_H_
#define HCOM_H_

#include <HcomHandler.h>
#include <Task.h>

#include "Lalinea.h"
#include "Lalinea_HcomData.h"

#define HCOM_TOGGLE_RANGE  5

#define HCOM_FLAG_STARTED          0
#define HCOM_FLAG_COM_GET_SETTINGS 1

class Hcom : public HcomHandler, public Task
{
private:
    uint8_t toggle = 0;
    uint8_t hcomflags = 0;


    void start();
    void run();
 
public:
    Hcom():Task(TASK_INTERVAL_HCOM){};
    void setup();
    void handle_com(uint8_t com);
    void handle_data(uint8_t type, uint8_t *data, uint8_t len);

};

#endif
