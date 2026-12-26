//#define DEBUG

#include <Arduino.h>
#include <WDT.h>
#include "Modules.h"

/*
 * abort() und exit() sperren Interrupts und verbleiben in einer Endlosschleife 
 * im Release Code wird durch den WDT ein Reset ausgeführt!
 * im Debug Code muss für einen Reset die reset() funktion aufgerufen werden 
 */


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
    noInterrupts(); // Alle maskierbaren Interrupts sperren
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
    noInterrupts(); // Alle maskierbaren Interrupts sperren
    // close sd card file!
    syslog.cleanup();
#ifdef DEBUG_VERSION
    NVIC_SystemReset();
#else
    mos_abort();   // endless loop                 
#endif
}

void Error::mos_wdt_reset()
{
#ifndef DEBUG_VERSION
    WDT.refresh();
#endif
}
