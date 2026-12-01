#ifndef APPLICATON_H_
#define APPLICATON_H_

// includes libraries/MaikOS/src/Options.h
#include <DebugPrint.h>
#include <SyslogPrint.h>

// set right APP in libraries/MaikOS/src/Options.h
#ifndef APP_DEFAULT
#error wrong APP defined
#endif

#include <Arduino_R4_Wifi.h>

enum APP_E_NUM {
    E_NUM_APPLICATION = E_NUM_APP,
};

#define CS_SDCARD              4
//#define RUN_LED_PIN            LED_BUILTIN    // 13
#define RUN_LED_PIN            3


#endif // APPLICATION_H_
