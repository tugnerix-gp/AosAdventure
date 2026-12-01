
#ifndef LALINEALC_UNO_H_
#define LALINEALC_UNO_H_

#include <DebugPrint.h>

#ifndef APP_LALINEA
#error wrong APP defined
#endif

#include <Arduino_Uno_R3.h>

enum APP_E_NUM {
    E_NUM_APPLICATION = E_NUM_APP,
    E_NUM_IR,
    E_NUM_LS,
    E_NUM_MC,
    E_NUM_LF
};

#define TASK_INTERVAL_CONTROL_PANEL (200L) // blink run LED
#define TASK_INTERVAL_SONIC (100L) // 0.1 sec
#define TASK_INTERVAL_MAN_CONTROL (20L) // milli sec
#define TASK_INTERVAL_LINE_TEST (3000L) // milli sec


// PWM pins (3, 5, 6, 9, 10, or 11)
//Define L298N Dual H-Bridge Motor Controller Pins

#define RightMotorSpeedPin 5     //RIGHT PWM pin connect MODEL-X ENA
#define RightMotorDirPin1  4     //Right Motor direction pin 1 to MODEL-X IN1 
#define RightMotorDirPin2  3     //Right Motor direction pin 2 to MODEL-X IN2

#define LeftMotorSpeedPin  6     //Left PWM pin connect MODEL-X ENB
#define LeftMotorDirPin1   7     //Left Motor direction pin 1 to MODEL-X IN3 
#define LeftMotorDirPin2   8     //Left Motor direction pin 1 to MODEL-X IN4 

#define IR_RECEIVER_PIN    2     // Digital Input 
#define RC_SERVO_PIN       9     // PWM  

#define ULTRA_SONIC_TRIG_PIN  11 // Digital Output
#define ULTRA_SONIC_ECHO_PIN  12 // Digital Input
#define RUN_LED_PIN            LED_BUILTIN    // 13

#define LINE_SENSOR_0  A0
#define LINE_SENSOR_1  A1
#define LINE_SENSOR_2  A2
#define LINE_SENSOR_3  A3
#define LINE_SENSOR_4  A4

#endif
