//#define DEBUG 

#include <avr/wdt.h>
#include "Application.h"
#include "Error.h"
#include "ControlPanel.h"
#include "Syslog.h"

/*
 * mos_abort() vom ErrorHandler.h bleibt in einer Endlosschleife.
 * Die Interrupts werden nicht gesperrt.
 * (abort() und exit(0) sollten nicht verwendet werden.
 * in Release Version wird durch den WDT ein Reset ausgeführt!
 * in Debug Version ist kein WDT aktiv und es wird an den reset_vector gesprungen.  
 */


Error error;

static void (*reset_vector)(void) = 0;    // declare reset fuction at address 0

void
Error::error(int num)
{
    panel.error_on();
    if (SYSLOGP_ERROR){
        SYSLOGP("num = ");
        SYSLOGP_VAR(num);
        SYSLOGP_END;
    }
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
        SYSLOGP("num = ");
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
    reset_vector(); // reset function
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
#if !defined DEBUG_VERSION
    wdt_reset();
#endif
}
