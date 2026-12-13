//#define DEBUG 

#include <libmaple/iwdg.h>
#include <libmaple/nvic.h>
#include "Modules.h"
#include "Error.h"

/*
 * abort() und exit() sperren Interrupts und verbleiben in einer Endlosschleife 
 * im Release Code wird durch den WDT ein Reset ausgeführt!
 * im Debug Code muss für einen Reset die reset() funktion aufgerufen werden 
 */

void
Error::error(int num)
{
    if (SYSLOGP_ERROR){
        SYSLOGP_VAR(num);
        SYSLOGP_END;
    }
}

/* RELEASE mode: WDT will reset the board
 * DEBUG mode: stay in an endless loop
 */
void Error::fatal(int num)
{
    MOS_WDT_RESET();
    if (SYSLOGP_FATAL){
        SYSLOGP_VAR(num);
        SYSLOGP_END;
    }
    // give time to write log
    delay(1000);
    // close sd card file!
    syslog.cleanup();
    // Interrupts disabled
    abort(); // endless loop, wdt reset
}

/* RELEASE mode: WDT will reset the board
 * DEBUG mode: do hard reset
 */
void Error::reset()
{
    MOS_WDT_RESET();
    if (SYSLOGP_INFO){
        SYSLOGP("RESET");
        SYSLOGP_END;
    }
    // give time to write log
    delay(1000);
#ifdef DEBUG_VERSION
    // Interrupts disabled
    noInterrupts();
    nvic_sys_reset();
#else
    // close sd card file!
    syslog.cleanup();
    // Interrupts disabled
    exit(0);   // endless loop, wdt reset                 
#endif
}

void Error::mos_wdt_reset()
{
#if !(defined DEBUG_VERSION)
    iwdg_feed();
#endif
}
