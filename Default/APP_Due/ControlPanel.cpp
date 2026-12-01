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
    pinMode(error_LED, OUTPUT);
    pinMode(ok_LED, OUTPUT);

    Flags::set(dflags, D_FLAG_RUN_STATE);
    Flags::set(dflags, D_FLAG_ERROR_STATE);
    Flags::set(dflags, D_FLAG_OK_STATE);

    digitalWrite(run_LED, Flags::get(dflags, D_FLAG_RUN_STATE));
    digitalWrite(error_LED, Flags::get(dflags, D_FLAG_ERROR_STATE));
    digitalWrite(ok_LED, Flags::get(dflags, D_FLAG_OK_STATE));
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

        if (Flags::get(dflags, D_FLAG_ERROR_BLINK)) {
            // if the LED is off turn it on and vice-versa:
            if (Flags::get(dflags, D_FLAG_ERROR_STATE)) {
                Flags::clear(dflags, D_FLAG_ERROR_STATE);
            } else {
                Flags::set(dflags, D_FLAG_ERROR_STATE);
            }

            // set the LED with the ledState of the variable:
            digitalWrite(error_LED, Flags::get(dflags, D_FLAG_ERROR_STATE));
        }

        if (Flags::get(dflags, D_FLAG_OK_BLINK)) {
            // if the LED is off turn it on and vice-versa:
            if (Flags::get(dflags, D_FLAG_OK_STATE)) {
                Flags::clear(dflags, D_FLAG_OK_STATE);
            } else {
                Flags::set(dflags, D_FLAG_OK_STATE);
            }

            // set the LED with the ledState of the variable:
            digitalWrite(ok_LED, Flags::get(dflags, D_FLAG_OK_STATE));
        }
}

// gibt den freien Speicherbereich zwischen Stack und Heap zurück!
int ControlPanel::freeRam()
{
    char top;
    return &top - reinterpret_cast<char*>(sbrk(0));
}


void ControlPanel::error_on()
{
    Flags::clear(dflags, D_FLAG_ERROR_BLINK);
    Flags::set(dflags, D_FLAG_ERROR_STATE);
    digitalWrite(error_LED, Flags::get(dflags, D_FLAG_ERROR_STATE));
}

void ControlPanel::error_off()
{
    Flags::clear(dflags, D_FLAG_ERROR_BLINK);
    Flags::clear(dflags, D_FLAG_ERROR_STATE);
    digitalWrite(error_LED, Flags::get(dflags, D_FLAG_ERROR_STATE));
}

void ControlPanel::error_blink()
{
    Flags::set(dflags, D_FLAG_ERROR_BLINK);
}

void ControlPanel::ok_on()
{
    Flags::clear(dflags, D_FLAG_OK_BLINK);
    Flags::set(dflags, D_FLAG_OK_STATE);
    digitalWrite(ok_LED, Flags::get(dflags, D_FLAG_OK_STATE));
}

void ControlPanel::ok_off()
{
    Flags::clear(dflags, D_FLAG_OK_BLINK);
    Flags::clear(dflags, D_FLAG_OK_STATE);
    digitalWrite(ok_LED, Flags::get(dflags, D_FLAG_OK_STATE));
}

void ControlPanel::ok_blink()
{
    Flags::set(dflags, D_FLAG_OK_BLINK);
}
