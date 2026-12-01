
#ifndef CONTROLPANAL_H_
#define CONTROLPANAL_H_

#include <Task.h>
#include <Bounce2.h>
#include "Kermit-Sensor.h"

#define D_FLAG_RUN_STATE 0
#define D_FLAG_ERROR_STATE    1
#define D_FLAG_ERROR_BLINK    2

class ControlPanel : public Task
{
  private:

    Bounce2::Button button;

    const int run_LED = RUN_LED_PIN;
    const int error_LED = ERROR_LED_PIN;

    // turn the run, error, ok LED on
    uint8_t dflags = 0;

    void run();


  public:
    bool button_state_pressed = false;

    ControlPanel();
    void setup();
    int freeRam();

    void error_on();
    void error_off();
    void error_blink();


};


extern ControlPanel panel;

#endif
