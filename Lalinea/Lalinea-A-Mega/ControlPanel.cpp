#include <Flags.h>
#include "Moduls.h"


ControlPanel::ControlPanel(uint8_t port)
  : MePort(port), Task(TASK_INTERVAL_CONTROL_PANEL)
{
    yellow_LED = s2;
    red_LED = s1;
}

void ControlPanel::setup() {
  pinMode(yellow_LED, OUTPUT);
  pinMode(red_LED, OUTPUT);

  Flags::set(dflags, D_FLAG_YELLOW_STATE);
  digitalWrite(yellow_LED, Flags::get(dflags, D_FLAG_YELLOW_STATE));
  digitalWrite(red_LED, Flags::get(dflags, D_FLAG_RED_STATE));

}

void ControlPanel::run() {
    // if the LED is off turn it on and vice-versa:
  if (Flags::get(dflags, D_FLAG_YELLOW_STATE)) {
    Flags::clear(dflags, D_FLAG_YELLOW_STATE);
  } else {
    Flags::set(dflags, D_FLAG_YELLOW_STATE);
  }

    // set the LED with the ledState of the variable:
  digitalWrite(yellow_LED, Flags::get(dflags, D_FLAG_YELLOW_STATE));
  
  if (Flags::get(dflags, D_FLAG_RED_BLINK)){
    // if the LED is off turn it on and vice-versa:
    if (Flags::get(dflags, D_FLAG_RED_STATE)) {
      Flags::clear(dflags, D_FLAG_RED_STATE);
    } else {
      Flags::set(dflags, D_FLAG_RED_STATE);
    }
  
    // set the LED with the ledState of the variable:
    digitalWrite(red_LED, Flags::get(dflags, D_FLAG_RED_STATE));
  }
}

void ControlPanel::red_on()
{
  Flags::clear(dflags, D_FLAG_RED_BLINK);
  Flags::set(dflags, D_FLAG_RED_STATE);
  digitalWrite(red_LED, Flags::get(dflags, D_FLAG_RED_STATE));
}

void ControlPanel::red_off()
{
  Flags::clear(dflags, D_FLAG_RED_BLINK);
  Flags::clear(dflags, D_FLAG_RED_STATE);
  digitalWrite(red_LED, Flags::get(dflags, D_FLAG_RED_STATE));
}

void ControlPanel::red_blink()
{
  Flags::set(dflags, D_FLAG_RED_BLINK);
}


// gibt den freien Speicherbereich zwischen Stack und Heap zurück!
int ControlPanel::freeRam()
{

    extern int __heap_start;
    extern char *__brkval;

    int v;                      // locale Variablen liegen am Stack!

    return (int) &v - (__brkval == 0 ? (int) &__heap_start : (int) __brkval);

}
