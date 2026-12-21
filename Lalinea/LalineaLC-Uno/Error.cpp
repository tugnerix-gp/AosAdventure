//#define DEBUG

#include <Arduino.h>
#include <avr/wdt.h>
#include "Error.h"
#include "Moduls.h"

/*
 * //abort() und exit() sperren Interrupts und verbleiben in einer Endlosschleife 
 * use mos_abort()
 * im Release Code wird durch den WDT ein Reset ausgeführt!
 * im Debug Code muss für einen Reset die reset() funktion aufgerufen werden 
 */


static void(* reset_vector) (void) = 0;  // declare reset fuction at address 0

void Error::error(int num)
{
    LOGP("ERR ");
    LOGP_VAR_LN(num);
}

void Error::fatal(int num)
{
    MOS_WDT_RESET();
    LOGP("PANIK ");
    LOGP_VAR_LN(num);
    // give time to print log
    delay(1000);
    // disable interrupts
    noInterrupts();
    mos_abort(); // endless looop
}

void Error::reset()
{
    MOS_WDT_RESET();
    LOGP_LN("RESET");
    // give time to write log
    delay(1000);
    // Interrupts disabled
    noInterrupts();
#ifdef DEBUG_VERSION
    reset_vector();
#else
    mos_abort();   // endless loop                 
#endif
}



void Error::mos_wdt_reset()
{
#if !defined DEBUG_VERSION
    wdt_reset();
#endif
}
