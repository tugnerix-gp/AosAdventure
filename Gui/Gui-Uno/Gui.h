#ifndef GUI_H_
#define GUI_H_

#include <DebugPrint.h>

#ifndef APP_DEFAULT
#error wrong APP defined
#endif

#include <Arduino_Uno_R3.h>


enum APP_E_NUM {
    E_NUM_APPLICATION = E_NUM_APP,
};


#define RUN_LED_PIN           LED_BUILTIN    // 13
#define LCD_RST               A4

#endif                          // GUI_H_
