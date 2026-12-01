
#ifndef CONTROL_PANEL_H_
#define CONTROL_PANEL_H_

#include <Task.h>
#include "Rudolf-Wifi.h"

class ControlPanel : public Task {
private:
    const int run_LED = RUN_LED_PIN;
    uint8_t led_state;
    char *stack_start;
    uint32_t max_stack = 0;
    void run();
    
public:

    ControlPanel():Task(TASK_INTERVAL_CONTROL_PANEL){};
    void setup();
    uint32_t stackSize();
    void stackStart(char *start);
    uint32_t freeHeapSize();

};

extern ControlPanel panel;

#endif
