#ifndef HCOM_H_
#define HCOM_H_

#include <HcomHandler.h>
#include <Task.h>

#include "Kermit-Sensor.h"
#include "HcomData.h"

class Hcom : public HcomHandler
{
private:
    void send_relay_state();

public:
    void handle_com(uint8_t com);
    void handle_data(uint8_t type, uint8_t *data, uint8_t len);

};

#endif
