
#include <Flags.h>
#include <MaikAP-Rudolf.h>
#include <PixelStrip.h>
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
    pinMode(yellow_LED, OUTPUT);
    Flags::set(dflags, D_FLAG_YELLOW_STATE); // turn yellow LED on
    digitalWrite(yellow_LED, Flags::get(dflags, D_FLAG_YELLOW_STATE));

    pinMode(BUTTON_PIN, INPUT_PULLUP);
    button.attach(BUTTON_PIN);
    button.interval(100);       // 100ms zum Entprellen
    // INDICATE THAT THE LOW STATE CORRESPONDS TO PHYSICALLY PRESSING THE BUTTON
    button.setPressedState(LOW);
}

void ControlPanel::run()
{
    // if the LED is off turn it on and vice-versa:
    if (Flags::get(dflags, D_FLAG_YELLOW_STATE)) {
        Flags::clear(dflags, D_FLAG_YELLOW_STATE);
    } else {
        Flags::set(dflags, D_FLAG_YELLOW_STATE);
    }
    
    // set the LED with the ledState of the variable:
    digitalWrite(yellow_LED, Flags::get(dflags, D_FLAG_YELLOW_STATE));
    
    button.update();
    if (button.pressed()) {
        button_state_pressed = true;
        DEBUGP_LN("Button pressed");
    }
    if (button.released()) {
        button_state_pressed = false;
        DEBUGP_LN("Button released");
    }
    
    poti_val = analogRead(ANALOG_POTI_PIN);

    if (button_state_pressed){
        unsigned int b = poti_val / 4;
        rudolf.app.brightness = b;
#ifdef USE_PIXEL            
        pixel_strip1.setBrightness();
#endif
#ifdef USE_MATRIX
        matrix.setBrightness();
#endif
    }
}

// gibt den freien Speicherbereich zwischen Stack und Heap zurück!
int ControlPanel::freeRam()
{

    extern int __heap_start;
    extern char *__brkval;

    int v;                      // locale Variablen liegen am Stack!

    return (int) &v - (__brkval == 0 ? (int) &__heap_start : (int) __brkval);

}
