
#ifndef CONTROL_PANEL_H_
#define CONTROL_PANEL_H_

#ifdef ME_PORT_DEFINED
#include <MePort.h>
#endif /* ME_PORT_DEFINED */

#include <Task.h>

#define D_FLAG_YELLOW_STATE 0
#define D_FLAG_RED_STATE    1
#define D_FLAG_RED_BLINK    2


class ControlPanel : public MePort, public Task
{
private:
  int yellow_LED;  // the number of the LED pin
  int red_LED;              // the number of the LED pin

  uint8_t dflags = 0;
  
  void run();

public:
    ControlPanel(uint8_t port);

    void setup();
    
    void red_on();
    void red_off();
    void red_blink();

    int freeRam();
};



#endif // CONTROL_PANEL_H_
