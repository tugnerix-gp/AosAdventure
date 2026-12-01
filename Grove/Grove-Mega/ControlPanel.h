
#ifndef CONTROLPANAL_H_
#define CONTROLPANAL_H_

#include <Task.h>
#include "Grove.h"
#include <Bounce2.h>

#define D_FLAG_RUN_STATE 0
#define D_FLAG_ERROR_STATE    1
#define D_FLAG_ERROR_BLINK    2
#define D_FLAG_OK_STATE    3
#define D_FLAG_OK_BLINK    4

class ControlPanel : public Task
{
  private:

    Bounce2::Button button1;
    Bounce2::Button button2;

    const int run_LED = RUN_LED_PIN;
    const int error_LED = ERROR_LED_PIN;
    const int ok_LED = OK_LED_PIN;

    // turn the run, error, ok LED on
    uint8_t dflags = 0;
    bool dc_mot_start = false;
    bool dc_mot_dir = false;

    void run();


  public:
    bool button1_state_pressed = false;
    bool button2_state_pressed = false;
    unsigned int poti_val = 0;

    ControlPanel();
    void setup();
    int freeRam();

    void error_on();
    void error_off();
    void error_blink();

    void ok_on();
    void ok_off();
    void ok_blink();

};

extern ControlPanel panel;


#endif
