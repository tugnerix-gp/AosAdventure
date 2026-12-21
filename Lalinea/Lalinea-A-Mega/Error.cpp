//#define DEBUG

#include <Arduino.h>
#include <avr/wdt.h>
#include "Error.h"
#include "Moduls.h"

/*
 * Benutze mos_abort() statt exit(0) und abort().
 * im Release Code wird durch den WDT ein Reset ausgeführt!
 * im Debug Code muss für einen Reset die reset() funktion aufgerufen werden 
 */


Error error;


static void(* reset_vector) (void) = 0;  // declare reset fuction at address 0


void
Error::error(int num)
{
    panel.red_on();
    MOS_WDT_RESET();
    LOGP("ERR: ");
    LOGP_VAR_LN(num);
    delay(500);
    panel.red_off();
}

/* RELEASE mode: WDT will reset the board
 * DEBUG mode: stay in an endless loop
 */
void Error::fatal(int num)
{
    panel.red_on();
    MOS_WDT_RESET();
    LOGP("PANIK: ");
    LOGP_VAR_LN(num);
    // give time to print log
    delay(1000);
    // disable interrupts
    noInterrupts();
    mos_abort(); // endless loop, sperrt den Interrupt nicht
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
    // disable interrupts
    noInterrupts();
#ifdef DEBUG_VERSION
    reset_vector();
#else
    mos_abort();   // endless loop, sperrt den Interrupt nicht                 
#endif
}


void Error::mos_wdt_reset()
{
#if !defined DEBUG_VERSION
    wdt_reset();
#endif
}

