#ifndef KERMIT_H_
#define KERMIT_H_

#include <DebugPrint.h>

#ifndef APP_KERMIT
#error wrong APP defined
#endif

#include <Arduino_Uno_R3.h>
#include <MaikAP-Kermit.h>

#define ERROR_LED_PIN    3
#define BUTTON_PIN       4
#define DHT_PIN_1        5
//  FREE                 6
//  FREE                 7
#define RELAY_1_PIN      8
#define RELAY_2_PIN      9
//  FREE                 10
#define SOFT_UART_RX     11      // HCOM
#define SOFT_UART_TX     12      // HCOM
#define RUN_LED_PIN      LED_BUILTIN    // 13


#define LIGHT_SENSOR_1          A0
#define LIGHT_SENSOR_2          A1
#define RAIN_SENSOR_1           A2
#define WIND_SENSOR_1           A3

#define SENSOR_SDA              IC2_SDA
#define SENSOR_SCL              IC2_SCL


#endif                          // KERMIT_H_
