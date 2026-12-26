#include <Flags.h>
#include <stdlib.h>
#include "Modules.h"

ControlPanel panel;

ControlPanel::ControlPanel()
    :Task(TASK_INTERVAL_CONTROL_PANEL)
{
    button1 = Bounce2::Button();
    button2 = Bounce2::Button();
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

    pinMode(BUTTON_1_PIN, INPUT_PULLUP);
    pinMode(BUTTON_2_PIN, INPUT_PULLUP);
    button1.attach(BUTTON_1_PIN);
    button2.attach(BUTTON_2_PIN);
    button1.interval(100);       // 100ms zum Entprellen
    button2.interval(100);       // 100ms zum Entprellen
    // INDICATE THAT THE LOW STATE CORRESPONDS TO PHYSICALLY PRESSING THE BUTTON
    button1.setPressedState(LOW);
    button2.setPressedState(LOW);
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

        button1.update();
        if (button1.pressed()) {
            button1_state_pressed = true;
            DEBUGP_LN("Button 1 pressed");
            panel.ok_on();
        }
        if (button1.released()) {
            button1_state_pressed = false;
            DEBUGP_LN("Button 1 released");
            panel.ok_off();
        }

        button2.update();
        if (button2.pressed()) {
            button2_state_pressed = true;
            DEBUGP_LN("Button 1 pressed");
            panel.ok_blink();
        }
        if (button2.released()) {
            button2_state_pressed = false;
            DEBUGP_LN("Button 1 released");
            panel.ok_off();
        }

        poti_val = analogRead(POTENTIOMETER);
       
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

// nur die fragmentierten Lücken,
// der gesamte freie Heap ist dann freeStack() + freeHeap()
// da der Heap sich den Speicher aber mit den Stack teilt kann man das so nicht sagen
// je mehr der Heap wächst umso kleiner wird der Stack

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
