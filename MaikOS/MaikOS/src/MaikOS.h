#ifndef MAIK_OS_H_
#define MAIK_OS_H_

#include <Arduino.h>
#include "Options.h"
#include "ErrorHandler.h"

#ifdef DEBUG_VERSION
#define VERSION_TYPE   "debug"
#else
#define VERSION_TYPE   "release"
#endif

#define VERSION_NR     "0.1"
#define VERSION_STR    VERSION_NR "-" VERSION_TYPE

#define APP_NAME_LALINEA   "lalinea"      // Line following Robot
#define APP_NAME_RUDOLF    "rudolf"       // LED Pixel Matrix Display
#define APP_NAME_KERMIT    "kermit"       // Weather Station
#define APP_NAME_RANT      "rant"         // Random Number Generator
#define APP_NAME_JAMES     "james"        // Access and Time Control
#define APP_NAME_PROXI     "proxi"        // CNC Control
#define APP_NAME_POPCORN   "popcorn"      // Programmable Logic Controller
#define APP_NAME_DEFAULT   "default"      // Default Application

#if defined APP_LALINEA
#define APP_NAME APP_NAME_LALINEA
#elif defined APP_RUDOLF
#define APP_NAME APP_NAME_RUDOLF
#elif defined APP_KERMIT
#define APP_NAME APP_NAME_KERMIT
#elif defined APP_RANT
#define APP_NAME APP_NAME_RANT
#elif defined APP_JAMES
#define APP_NAME APP_NAME_JAMES
#elif defined APP_PROXI
#define APP_NAME APP_NAME_PROXI
#elif defined APP_POPCORN
#define APP_NAME APP_NAME_POPCORN
#elif defined APP_DEFAULT
#define APP_NAME APP_NAME_DEFAULT
#else
#define APP_NAME "unknown"
#endif

#define APP_INFO_STR   APP_NAME " " VERSION_STR ", " __DATE__ " : " BOARD_NAME


#if defined AVR
#define LITTLE_ENDIAN_CPU
//#define BIG_ENDIAN_CPU
#elif defined ESP8266
#define LITTLE_ENDIAN_CPU
//#define BIG_ENDIAN_CPU
#elif defined ESP32
#define LITTLE_ENDIAN_CPU
//#define BIG_ENDIAN_CPU
#elif defined ARDUINO_ARCH_RP2040
#define LITTLE_ENDIAN_CPU
//#define BIG_ENDIAN_CPU
#endif

#define SLOW_BAUD_RATE 9600
#define ESP_BAUD_RATE 74880
#define FAST_BAUD_RATE 115200

// Software Serial Baud Rate for max Arduino UNO and MEGA (16MHz)
// because of software timing don't go over 9600 
#define SOFT_BAUD_RATE SLOW_BAUD_RATE




class MaikOS
{
private:

public:
    ErrorHandler *err;
    void setup(ErrorHandler *error);
};

extern MaikOS maik;

#endif
