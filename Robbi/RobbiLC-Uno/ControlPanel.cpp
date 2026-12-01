#include <Flags.h>
#include "Application.h"
#include "ControlPanel.h"

ControlPanel panel;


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
    extern int __heap_start;
    extern char *__brkval;
    
    int v;                      // locale Variablen liegen am Stack!
    return (int) &v - (__brkval == 0 ? (int) &__heap_start : (int) __brkval);
}
