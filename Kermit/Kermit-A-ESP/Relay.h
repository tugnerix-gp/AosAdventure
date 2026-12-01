/*
 * Relay.h
 *
 *  Created on: 28.10.2022
 *      Author: maik
 */

#ifndef RELAY_H_
#define RELAY_H_

#define RELAY_0      0
#define RELAY_1      1

#include <Task.h>
#include "Kermit-Wifi.h"

enum RELAY_TASK_STATE
{
    RELAY_TASK_NON,
    RELAY_TASK_SYNC_RELAY_0,
    RELAY_TASK_SYNC_RELAY_1,
};
    
class Relay : public Task
{
  private:
    uint8_t rflags;
    enum RELAY_TASK_STATE task_state = RELAY_TASK_NON;
    void run();
    
  public:

    Relay():Task(1000){};
    void setup();
    void set(uint8_t relay_nr);
    void clear(uint8_t relay_nr);
    bool get(uint8_t relay_nr);
    void sync();

};



#endif                          /* RELAY_H_ */
