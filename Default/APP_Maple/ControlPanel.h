
#ifndef CONTROLPANAL_H_
#define CONTROLPANAL_H_

#include <Task.h>
#include "Application.h"

#define D_FLAG_RUN_STATE 0

class ControlPanel : public Task
{
  private:

    const int run_LED = RUN_LED_PIN;

    // turn the run, error, ok LED on
    uint8_t dflags = 0;

    void run();


  public:

    ControlPanel();
    void setup();
    int freeRam();
};



#endif
