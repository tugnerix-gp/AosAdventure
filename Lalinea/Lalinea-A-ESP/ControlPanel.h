
#ifndef CONTROL_PANEL_H_
#define CONTROL_PANEL_H_

#include <Task.h>
#include "Lalinea-Wifi.h"

class ControlPanel : public Task {
private:
    const int run_LED = RUN_LED_PIN;
    uint8_t led_state;
    void run();
    
public:
    ControlPanel():Task(200){};
    void setup();
    uint32_t freeStack();
    uint32_t freeHeap();

};

extern ControlPanel panel;

#endif
