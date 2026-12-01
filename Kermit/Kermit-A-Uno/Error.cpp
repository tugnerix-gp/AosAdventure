//#define DEBUG

#include <avr/wdt.h>
#include "Error.h"
#include "Kermit-Sensor.h"
#include "ControlPanel.h"

Error error;

/*
 * abort() und exit() sperren Interrupts und verbleiben in einer Endlosschleife 
 * im Release Code wird durch den WDT ein Reset ausgeführt!
 * im Debug Code muss für einen Reset die reset() funktion aufgerufen werden 
 */


static void (*reset_vector)(void) = 0;    // declare reset fuction at address 0


void
Error::error(int num)
{
    panel.error_on();
    LOGP("ERR ");
    LOGP_VAR_LN(num);
    panel.error_off();
}

/* RELEASE mode: WDT will reset the board
 * DEBUG mode: stay in an endless loop
 */
void Error::fatal(int num)
{
    WDT_TRIGGER();
    panel.error_on();
    LOGP("PANIK ");
    LOGP_VAR_LN(num);
    // give time to write log
    delay(1000);
    // Interrupts disabled
    abort(); // endless looop
}

/* RELEASE mode: WDT will reset the board
 * DEBUG mode: do hard reset
 */
void Error::reset()
{
    WDT_TRIGGER();
    panel.error_on();
    LOGP_LN("RESET");
    // give time to write log
    delay(1000);
#ifdef DEBUG_VERSION
    // Interrupts disabled
    noInterrupts();
    reset_vector();
#else
    // Interrupts disabled
    exit(0);   // endless loop                 
#endif
}


void Error::wdt_trigger()
{
#if !defined DEBUG_VERSION
    wdt_reset();
#endif
}
