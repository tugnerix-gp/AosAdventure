
#ifndef CONTROL_PANEL_H_
#define CONTROL_PANEL_H_

#include <Task.h>
#include "Application.h"

#define D_FLAG_YELLOW_STATE 0


class ControlPanel : public Task
{
private:
  int yellow_LED = RUN_LED_PIN;  // the number of the LED pin

  uint8_t dflags = 0;
  
  void run();

public:
    ControlPanel();

    void setup();
    
    int freeRam();
};



#endif // CONTROL_PANEL_H_
