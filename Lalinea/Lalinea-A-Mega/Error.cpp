//#define DEBUG

#include <Arduino.h>
#include <avr/wdt.h>
#include "Error.h"
#include "Moduls.h"

/*
 * abort() und exit() sperren Interrupts und verbleiben in einer Endlosschleife 
 * im Release Code wird durch den WDT ein Reset ausgeführt!
 * im Debug Code muss für einen Reset die reset() funktion aufgerufen werden 
 */


Error error;


static void(* reset_vector) (void) = 0;  // declare reset fuction at address 0


void
Error::error(int num)
{
    panel.red_on();
    LOGP("ERR ");
    LOGP_VAR_LN(num);
    panel.red_off();
}

/* RELEASE mode: WDT will reset the board
 * DEBUG mode: stay in an endless loop
 */
void Error::fatal(int num)
{
    panel.red_on();
    MOS_WDT_RESET();
    panel.red_on();
    LOGP("PANIK ");
    LOGP_VAR_LN(num);
    // give time to print log
    delay(1000);
    // disable interrupts
    abort(); // endless looop
}

/* RELEASE mode: WDT will reset the board
 * DEBUG mode: do hard reset
 */
void Error::reset()
{
    panel.red_on();
    MOS_WDT_RESET();
    LOGP_LN("RESET");
    // give time to print log
    delay(1000);
#ifdef DEBUG_VERSION
    // disable interrupts
    noInterrupts();
    reset_vector();
#else
    // disable interrupts
    exit(0);   // endless loop                 
#endif
}


void Error::mos_wdt_reset()
{
#if !defined DEBUG_VERSION
    wdt_reset();
#endif
}

