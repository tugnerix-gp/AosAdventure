#ifndef APPLICATION_H_
#define APPLICATION_H_

#include <DebugPrint.h>
#include <SyslogPrint.h>

#ifndef APP_DEFAULT
#error wrong APP defined
#endif

// Select one Board
#define ESP32_DEV_MODUL
//#define ESP32_C3_DEV_MODUL

#if defined ESP32_DEV_MODUL
#include <ESP32DevModule.h>
#elif defined ESP32_C3_DEV_MODUL
#include <ESP32_C3_DevModule.h>
#endif

#endif // APPLICATION_H_
