//#define DEBUG

#include <avr/wdt.h>
#include "Rudolf.h"
#include "Moduls.h"
#include "Error.h"

/*
 * abort() vom ErrorHandler.h sperrt Interrupts und bleibt in einer Endlosschleife.
 * 
 * in Release Version wird durch den WDT ein Reset ausgeführt!
 * in Debug Version ist kein WDT aktiv und es wird an den reset_vector gesprungen.  
 */


Error error;

static void (*reset_vector)(void) = 0;    // declare reset fuction at address 0

void
Error::error(int num)
{
    if (SYSLOGP_ERROR){
        SYSLOGP("num = ");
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
        SYSLOGP("num = ");
        SYSLOGP_VAR(num);
        SYSLOGP_END;
    }
    // give time to write log
    delay(1000);
    // close sd card file!
    syslog.cleanup();
    // Interrupts disabled
    noInterrupts();
    mos_abort(); // endless loop, wdt reset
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
    reset_vector(); // reset function
#else
    // close sd card file!
    syslog.cleanup();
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
