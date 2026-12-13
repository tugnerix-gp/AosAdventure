#ifndef SYSLOGPRINT_H_
#define SYSLOGPRINT_H_

#include "DebugPrint.h"

// Use allways these Macros!

// set SERIAL_SYSLOG for your needs!
#ifdef DEBUG_VERSION
//#define SYSLOG_OFF
#define SYSLOG_SERIAL
//#define SYSLOG_SDCARD
#else
//#define SYSLOG_OFF
//#define SYSLOG_SERIAL
#define SYSLOG_SDCARD
#endif

#ifdef SYSLOG_OFF
#define SYSLOGP_FATAL false
#define SYSLOGP_ERROR false
#define SYSLOGP_WARN false
#define SYSLOGP_INFO false
#define SYSLOGP_DEBUG false

#define SYSLOGP(txt)
#define SYSLOGP_VAR(var)
#define SYSLOGP_FMT(var, fmt)
//#define SYSLOG_PRINTF(...)
#define SYSLOGP_END
#endif

#ifdef SYSLOG_SERIAL
#define SYSLOGP_FATAL (Serial.print(F("-F-,")) ? true : false )
#define SYSLOGP_ERROR (Serial.print(F("-E-,")) ? true : false )
#define SYSLOGP_WARN (Serial.print(F("-W-,")) ? true : false )
#define SYSLOGP_INFO (Serial.print(F("-I-,")) ? true : false )
#define SYSLOGP_DEBUG (Serial.print(F("-D-,")) ? true : false )

#define SYSLOGP(txt) Serial.print(F(txt))
#define SYSLOGP_VAR(var) Serial.print(var)
#define SYSLOGP_FMT(var, fmt) Serial.print(var, fmt)
//#define SYSLOG_PRINTF(...) Serial.printf(__VA_ARGS__)
#define SYSLOGP_END Serial.print("\n")
#endif


#ifdef SYSLOG_SDCARD
#include <MaikOS_SD.h>
#define SYSLOGP_FATAL (maik_sd.syslog ? maik_sd.syslog->fatal() : false)
#define SYSLOGP_ERROR (maik_sd.syslog ? maik_sd.syslog->error() : false)
#define SYSLOGP_WARN (maik_sd.syslog ? maik_sd.syslog->warn() : false)
#define SYSLOGP_INFO (maik_sd.syslog ? maik_sd.syslog->info() : false)
#define SYSLOGP_DEBUG (maik_sd.syslog ? maik_sd.syslog->debug() : false)

#define SYSLOGP(txt) maik_sd.syslog->file.PRINT(txt)
#define SYSLOGP_VAR(var) maik_sd.syslog->file.PRINT_VAR(var)
#define SYSLOGP_FMT(var, fmt) maik_sd.syslog->file.PRINT_FMT(var, fmt)
//#define SYSLOG_PRINTF(...) maik_sd.syslog->file.printf(__VA_ARGS__)
#define SYSLOGP_END maik_sd.syslog->end()
#endif

#endif
