
#ifndef CONTROLPANAL_H_
#define CONTROLPANAL_H_

#include <Bounce2.h>
#include <Task.h>
#include "Rudolf.h"

#define D_FLAG_YELLOW_STATE 0

class ControlPanel : public Task
{
  private:

    Bounce2::Button button;

    const int yellow_LED = LED_BUILTIN; //LED_BUILTIN;  // the number of the LED pin

    uint8_t dflags = 0;

    void run();
    
  public:
    bool button_state_pressed = false;
    unsigned int poti_val = 0;

    ControlPanel();
    void setup();
    int freeStack();
    int freeHeap();

};

extern ControlPanel panel;


#endif
