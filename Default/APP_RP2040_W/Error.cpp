//#define DEBUG

#include "Modules.h"


void Error::error(int num)
{
    if (SYSLOGP_ERROR){
        SYSLOGP_VAR(num);
        SYSLOGP_END;
    }
}


void Error::fatal(int num)
{
    WDT_TRIGGER();
    if (SYSLOGP_FATAL){
        SYSLOGP_VAR(num);
        SYSLOGP_END;
    }
    // give time to print log
    delay(1000);
#ifdef DEBUG_VERSION
    // disable Interrupts
    noInterrupts();
    for(;;);                // wdt führt reset durch
#else
    // close cd card file
    syslog.cleanup();
    // disable Interrupts
    rp2040.reboot();
#endif
}

void Error::reset()
{
    WDT_TRIGGER();
    if (SYSLOGP_INFO){
        SYSLOGP("RESET");
        SYSLOGP_END;
    }
    // give time to print log
    delay(1000);
    // close cd card file
    syslog.cleanup();
    // disable Interrupts
    rp2040.reboot();
}

void Error::wdt_trigger()
{
#if !(defined DEBUG_VERSION)    
    rp2040.wdt_reset();
#endif
    yield();
}
