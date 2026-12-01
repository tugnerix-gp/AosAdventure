#ifndef APPLICATON_H_
#define APPLICATON_H_

#include <DebugPrint.h>

// set APP in libraries/MaikOS/src/Options.h
#ifndef APP_DEFAULT
#error wrong APP defined
#endif

#include <Arduino_Uno_R3.h>

// Use Pin 9 and 10 as digital Output for the servos
// as the timer  for pin 9 and 10 is used by the servo lib
#define SERVO_X_PIN      7
#define SERVO_A_PIN      8
#define SERVO_Z_PIN      9
#define SERVO_Y_PIN      10

// Servo Lib uses 16 bit timer for PWM Pins 9 and 10
// so we can only use 3, 11 5, 6 as PWM pins
#define MOTOR_A2_PIN       3
#define MOTOR_A1_PIN       11
#define MOTOR_B1_PIN       6
#define MOTOR_B2_PIN       5
//#define MOTOR_SLEEP_PIN    12

#define JOYSTICK_RIGHT_BUTTON   4
#define JOYSTICK_LEFT_BUTTON    2

#define RUN_LED_PIN      LED_BUILTIN    // 13

#define JOYSTICK_RIGHT_X     A0    
#define JOYSTICK_RIGHT_Y     A1    
#define JOYSTICK_LEFT_X      A2    
#define JOYSTICK_LEFT_Y      A3    



// Tasks
#define TASK_INTERVALL_JOYSTICK        50L  //ms
#define SERVO_CONTROL_TASK_INTERVAL    20L  //ms


#endif // APPLICATION_H_
