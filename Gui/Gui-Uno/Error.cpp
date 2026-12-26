//#define DEBUG

#include <avr/wdt.h>
#include "Gui.h"
#include "Error.h"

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
    LOGP("ERR ");
    LOGP_VAR_LN(num);
}

/* RELEASE mode: WDT will reset the board
 * DEBUG mode: stay in an endless loop
 */
void Error::fatal(int num)
{
    MOS_WDT_RESET();
    LOGP("PANIK ");
    LOGP_VAR_LN(num);
    // give time to write log
    delay(1000);
    // Interrupts disabled
    noInterrupts();
    mos_abort(); // endless looop
}

/* RELEASE mode: WDT will reset the board
 * DEBUG mode: do hard reset
 */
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
    // Interrupts disabled
    mos_abort();   // endless loop                 
#endif
}

void Error::mos_wdt_reset()
{
#if !defined DEBUG_VERSION
    wdt_reset();
#endif
}
