#include <Flags.h>
#include "Modules.h"

ControlPanel::ControlPanel()
    :Task(TASK_INTERVAL_CONTROL_PANEL)
{
}

void
ControlPanel::setup()
{
#if 0
    pinMode(run_LED, OUTPUT);

    Flags::set(dflags, D_FLAG_RUN_STATE);
    digitalWrite(run_LED, Flags::get(dflags, D_FLAG_RUN_STATE));
#endif
}

void ControlPanel::run()
{
#if 0    
    // if the LED is off turn it on and vice-versa:
    if (Flags::get(dflags, D_FLAG_RUN_STATE)) {
        Flags::clear(dflags, D_FLAG_RUN_STATE);
    } else {
        Flags::set(dflags, D_FLAG_RUN_STATE);
    }
    
    // set the LED with the ledState of the variable:
    digitalWrite(run_LED, Flags::get(dflags, D_FLAG_RUN_STATE));
#endif
}

extern "C" char* sbrk(int incr);

// gibt den freien Speicherbereich zwischen Stack und Heap zurück!
int ControlPanel::freeRam()
{
    char top; // Aktuelle Adresse auf dem Stack
    return &top - reinterpret_cast<char*>(sbrk(0));
}
