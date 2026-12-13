//#define DEBUG

#include "Error.h"
#include "Rudolf-Wifi.h"
#include "ControlPanel.h"
#include "Syslog.h"


/* ESP.reset() is a hard reset
 * and can leave some of the registers in the old state
 *  which can lead to problems,
 *  its more or less like the reset button on the PC.
 */

/* ESP.restart() tells the SDK to reboot,
 * so its a more clean reboot, use this one if possible.
 */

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
    // Interrupts nicht sperren damit Software WDT einen Stack Trace auslösen kann.
    //noInterrupts();
    for(;;);                // wdt führt reset durch
#else
    // close SD card file
    syslog.cleanup();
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
    // close SD card file
    syslog.cleanup();
    ESP.restart();
}

void Error::mos_wdt_reset()
{
    yield();
}
