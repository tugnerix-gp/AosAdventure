#include <Flags.h>
#include "Moduls.h"

ControlPanel panel;

ControlPanel::ControlPanel()
    :Task(TASK_INTERVAL_CONTROL_PANEL)
{
    button = Bounce2::Button();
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

    pinMode(BUTTON_PIN, INPUT_PULLUP);
    button.attach(BUTTON_PIN);
    button.interval(100);       // 100ms zum Entprellen
    // INDICATE THAT THE LOW STATE CORRESPONDS TO PHYSICALLY PRESSING THE BUTTON
    button.setPressedState(LOW);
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

        button.update();
        if (button.pressed()) {
            button_state_pressed = true;
            DEBUGP_LN("Button pressed");
        }
        if (button.released()) {
            button_state_pressed = false;
            DEBUGP_LN("Button released");
        }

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

extern int __heap_start;
extern char *__brkval;

// gibt den freien Speicherbereich zwischen Stack und Heap zurück!
int ControlPanel::freeStack()
{
    int v;                      // locale Variablen liegen am Stack!

    return (int) &v - (__brkval == 0 ? (int) &__heap_start : (int) __brkval);
}

struct __freelist {
  size_t sz;
  struct __freelist *nx;
};
extern struct __freelist *__flp;

// Gesamter freier Heap inklusive fragmentierter Lücken

int ControlPanel::freeHeap() {
  int free_list_size = 0;
  struct __freelist *current;

  for (current = __flp; current != NULL; current = current->nx) {
    free_list_size += 2;
    free_list_size += (int) current->sz;
  }

  return free_list_size;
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
