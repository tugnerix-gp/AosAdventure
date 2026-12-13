//#define DEBUG

#include "Modules.h"

Error error;

void Error::error(int num)
{
    if (SYSLOGP_ERROR){
        SYSLOGP_VAR(num);
        SYSLOGP_END;
    }
}

void Error::fatal(int num)
{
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
    ESP.restart();
#endif
}

void Error::reset()
{
    if (SYSLOGP_INFO){
        SYSLOGP("RESET");
        SYSLOGP_END;
    }
    // give time to print log
    delay(1000);
    // close cd card file
    syslog.cleanup();
    // disable Interrupts
    ESP.restart();
}

void Error::mos_wdt_reset()
{
    yield();
}
