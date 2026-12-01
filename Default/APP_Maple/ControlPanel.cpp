#include <Flags.h>
#include "Modules.h"

extern "C" char* sbrk(int incr);

ControlPanel::ControlPanel()
    :Task(TASK_INTERVAL_CONTROL_PANEL)
{
}

void
 ControlPanel::setup()
{
    pinMode(run_LED, OUTPUT);

    Flags::set(dflags, D_FLAG_RUN_STATE);

    digitalWrite(run_LED, Flags::get(dflags, D_FLAG_RUN_STATE));
}

void ControlPanel::run()
{
        // if the LED is off turn it on and vice-versa:
        if (Flags::get(dflags, D_FLAG_RUN_STATE)) {
            Flags::clear(dflags, D_FLAG_RUN_STATE);
        } else {
            Flags::set(dflags, D_FLAG_RUN_STATE);
        }

        // set the LED with the ledState of the variable:
        digitalWrite(run_LED, Flags::get(dflags, D_FLAG_RUN_STATE));
}

// gibt den freien Speicherbereich zwischen Stack und Heap zurück!
int ControlPanel::freeRam()
{
    char top;
    return &top - reinterpret_cast<char*>(sbrk(0));
}
