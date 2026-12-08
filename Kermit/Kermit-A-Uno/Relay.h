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

#include "Kermit-Sensor.h"

class Relay {
  private:
    uint8_t rflags;

  public:

    void setup();
    void set(uint8_t relay_nr);
    void clear(uint8_t relay_nr);
    bool get(uint8_t relay_nr);
    uint8_t get_state();
    
};



#endif                          /* RELAY_H_ */
