//#define DEBUG

#include <avr/wdt.h>
#include "Application.h"
#include "Error.h"

/*
 * mos_abort() vom ErrorHandler.h bleibt in einer Endlosschleife.
 * 
 * in Release Version wird durch den WDT ein Reset ausgeführt!
 * in Debug Version ist kein WDT aktiv und es wird an den reset_vector gesprungen.  
 */

Error error;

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
#ifdef DEBUG_VERSION
    // Interrupts disabled
    noInterrupts();
    reset_vector();
#else
    // Interrupts disabled
    noInterrupts();
    mos_abort();   // endless loop, wdt reset                 
#endif
}

void Error::mos_wdt_reset()
{
#if !defined DEBUG_VERSION
    wdt_reset();
#endif
}
