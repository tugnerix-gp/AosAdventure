//#define DEBUG

#include <avr/wdt.h>
#include "Rudolf.h"
#include "Moduls.h"
#include "Error.h"

/*
 * abort() und exit() sperren Interrupts und verbleiben in einer Endlosschleife 
 * im Release Code wird durch den WDT ein Reset ausgeführt!
 * im Debug Code muss für einen Reset die reset() funktion aufgerufen werden 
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
    WDT_TRIGGER();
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
    abort(); // endless loop, wdt reset
}

/* RELEASE mode: WDT will reset the board
 * DEBUG mode: do hard reset
 */
void Error::reset()
{
    WDT_TRIGGER();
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
    exit(0);   // endless loop, wdt reset                 
#endif
}


void Error::wdt_trigger()
{
#if !defined DEBUG_VERSION
    wdt_reset();
#endif
}
