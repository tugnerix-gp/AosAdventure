#ifndef KERMIT_MEGA_H_
#define KERMIT_MEGA_H_

#include <DebugPrint.h>
#include <SyslogPrint.h>

#ifndef APP_KERMIT
#error wrong APP defined
#endif

#include <Arduino_Mega_2560.h>
#include <MaikAP-Kermit.h>

#define CS_SDCARD               4
#define BUTTON_PIN              9
#define CS_ETHERNET             10
#define RUN_LED_PIN             LED_BUILTIN    // 13

#define OK_LED_PIN              22
#define ERROR_LED_PIN           23
#define RELAY_1_PIN             24
#define RELAY_2_PIN             25
#define DHT_PIN_1               26
#define DHT_PIN_2               27
#define W5500_RST               28

#define LIGHT_SENSOR_1          A0
#define LIGHT_SENSOR_2          A1
#define RAIN_SENSOR_1           A3

#define ANALOG_RANDOM_SEED      A5

#endif                          // KERMIT_H_
