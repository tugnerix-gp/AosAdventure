#ifndef APPLICATON_H_
#define APPLICATON_H_

#include <DebugPrint.h>

// set APP in libraries/MaikOS/src/Options.h
#ifndef APP_DEFAULT
#error wrong APP defined
#endif

#include <Arduino_Uno_R3.h>


// Servo Lib uses 16 bit timer for PWM Pins 9 and 10

#define MOTOR_A_PWM_PIN    6
#define MOTOR_A2_PIN       7
#define MOTOR_A1_PIN       8
#define MOTOR_B1_PIN       9
#define MOTOR_B2_PIN       10
#define MOTOR_B_PWM_PIN    5
//#define MOTOR_SLEEP_PIN    11

#define RUN_LED_PIN      LED_BUILTIN    // 13


#endif // APPLICATION_H_
