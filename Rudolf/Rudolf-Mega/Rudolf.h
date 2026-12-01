#ifndef RUDOLF_MEGA_H_
#define RUDOLF_MEGA_H_

#include <DebugPrint.h>
#include <SyslogPrint.h>

#ifndef APP_RUDOLF
#error wrong APP defined
#endif

#include <Arduino_Mega_2560.h>
#include <MaikAP-Rudolf.h>

#define GRB_STRIP_ROT          5
#define GRB_STRIP_GRUEN        6
#define GRB_STRIP_BLAU         7
#define PIXEL_STRIP_1_PIN      8
#define CS_SDCARD              4
#define BUTTON_PIN             9
#define CS_ETHERNET            10
#define RUN_LED_PIN            LED_BUILTIN    // 13

#define RELAY_1_PIN            22
#define RELAY_2_PIN            23
#define MATRIX_PIN_1           24

#define ANALOG_POTI_PIN        A4
#define ANALOG_RAND_SEED       A5

#endif
