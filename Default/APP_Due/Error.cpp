//#define DEBUG 

#include <watchdog.h>
#include "Modules.h"
#include "Error.h"

/*
 * abort() und exit() sperren Interrupts und verbleiben in einer Endlosschleife. 
 * abort() und exit() durch mos_abort() ersetzt.
 * Im Release Code wird durch den WDT ein Reset ausgeführt!
 * Im Debug Code muss für einen Reset die reset() funktion aufgerufen werden. 
 */

void
Error::error(int num)
{
    panel.error_on();
    if (SYSLOGP_ERROR){
        SYSLOGP_VAR(num);
        SYSLOGP_END;
    }
    delay(1000);
    panel.error_off();
}

/* RELEASE mode: WDT will reset the board
 * DEBUG mode: stay in an endless loop
 */
void Error::fatal(int num)
{
    panel.error_on();
    MOS_WDT_RESET();
    if (SYSLOGP_FATAL){
        SYSLOGP_VAR(num);
        SYSLOGP_END;
    }
    // give time to write log
    delay(1000);
    // close sd card file!
    syslog.cleanup();
    panel.ok_on();
    // Interrupts disabled
    noInterrupts();
    mos_abort(); // endless loop, wdt reset
}

/* RELEASE mode: WDT will reset the board
 * DEBUG mode: do hard reset
 */
void Error::reset()
{
    panel.error_on();
    MOS_WDT_RESET();
    if (SYSLOGP_INFO){
        SYSLOGP("RESET");
        SYSLOGP_END;
    }
    // give time to write log
    delay(1000);
#ifdef DEBUG_VERSION
    panel.ok_on();
    // Interrupts disabled
    noInterrupts();
    rstc_start_software_reset(RSTC);
#else
    // close sd card file!
    syslog.cleanup();
    panel.ok_on();
    // Interrupts disabled
    noInterrupts();
    mos_abort();   // endless loop, wdt reset                 
#endif
}

void Error::mos_wdt_reset()
{
#if !(defined DEBUG_VERSION)
    watchdogReset();
#endif
}
