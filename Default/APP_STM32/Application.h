#ifndef APPLICATION_H_
#define APPLICATION_H_

#include <DebugPrint.h>
#include <SyslogPrint.h>

#ifndef APP_DEFAULT
#error wrong APP defined
#endif

// Select one Board
//#define BLUEPILL
#define BLACKPILL
//#define STM32F3_DISCOVERY

#if defined BLUEPILL
#include <BluePill.h>
#elif defined BLACKPILL
#include <BlackPill.h>
#elif defined STM32F3_DISCOVERY
#include <STM32F3-Discovery.h>
#endif


enum APP_E_NUM {
    E_NUM_APPLICATION = E_NUM_APP,
};


#define CS_SDCARD              STM32_CS_SDCARD
#define CS_ETHERNET            STM32_CS_ETHERNET

#define RUN_LED_PIN            LED_BUILTIN

#endif  // APPLICATION_H_
