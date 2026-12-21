
#ifndef CONTROL_PANEL_H_
#define CONTROL_PANEL_H_

#include <Task.h>
#include "Kermit-Wifi.h"

class ControlPanel : public Task {
private:
    const int run_LED = RUN_LED_PIN;
    uint8_t led_state;
    void run();
    
public:
    ControlPanel():Task(TASK_INTERVAL_CONTROL_PANEL){};
    void setup();
    uint32_t freeStack();
    uint32_t freeHeap();

};

extern ControlPanel panel;

#endif
