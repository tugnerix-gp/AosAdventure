#ifndef APPLICATON_H_
#define APPLICATON_H_

#include <DebugPrint.h>

// set APP in libraries/MaikOS/src/Options.h
#ifndef APP_DEFAULT
#error wrong APP defined
#endif

#include <Arduino_Uno_R3.h>


// Servo Lib uses 16 bit timer for PWM Pins 9 and 10

#define X_STEP_PIN    2
#define Y_STEP_PIN    3
#define Z_STEP_PIN    4

#define X_DIR_PIN    5
#define Y_DIR_PIN    6
#define Z_DIR_PIN    7

#define CNC_ENABLE_PIN    8
#define X_END_STOP_PIN    9
#define Y_END_STOP_PIN    10
#define Z_END_STOP_PIN    11

//#define SPIN_ENABLE_PIN    12
//#define SPIN_DIR_PIN       13
#define RUN_LED_PIN      LED_BUILTIN    // 13


#endif // APPLICATION_H_
