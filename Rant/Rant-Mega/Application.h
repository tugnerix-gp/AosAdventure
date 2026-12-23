#ifndef APPLICATION_H_
#define APPLICATION_H_

#include <DebugPrint.h>
#include <SyslogPrint.h>

#ifndef APP_RANT
#error wrong APP defined
#endif

#include <Arduino_Mega_2560.h>


enum APP_E_NUM {
    E_NUM_APPLICATION = E_NUM_APP,
};

#define W5500_RST               28
#define TFT_RST                 29
#define OK_LED_PIN              30
#define ERROR_LED_PIN           31
#define RUN_LED_PIN             32
#define RANT_SIG                33
#define CS_SDCARD               34
#define CS_ETHERNET             10 //35

#define ANALOG_5                A5
#define ANALOG_RANDOM_SEED      A6

#endif  // APPLICATION_H_
