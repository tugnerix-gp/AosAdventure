#ifndef GROVE_H_
#define GROVE_H_

#include <DebugPrint.h>
#include <SyslogPrint.h>

#ifndef APP_DEFAULT
#error wrong APP defined
#endif

#include <Arduino_Mega_2560.h>


#define TASK_INTERVAL_ACCELEROMETER (1000L * 3)   // alle 3 sec Werte auslesen
#define TASK_INTERVAL_BAROMETER     (1000L * 30)   // alle 30 sec Werte auslesen, alle 10 sec gesendet (HCOM)
#define TASK_INTERVAL_HUMIDITY      (1000L * 30)   // alle 30 sec Werte auslesen, alle 10 sec gesendet (HCOM)
#define TASK_INTERVAL_LOGGER        (1000L * 60 * 5)   // all 5 min Daten speichern
#define TASK_INTERVAL_DISPLAY       (1000L * 60 * 5)   // all 5 min Daten an das Display senden
#define TASK_INTERVAL_RTC           (1000L * 5)        // RTC Task ausfuehren
#define TASK_INTERVAL_RTC_SYNC      (1000L * 60 * 60 * 24) // RTC alle 24 h mit NTP syncronisieren


enum APP_E_NUM {
    E_NUM_APPLICATION = E_NUM_APP,
    E_NUM_HUMIDITY
};

#define DC_MOT_B1_PIN          2    // ethernet shield eth interrupt loet pads jumper offen
#define DC_MOT_B2_PIN          3
#define CS_SDCARD              4
#define DC_MOT_A1_PIN          5
#define DC_MOT_A2_PIN          6
#define DHT_PIN                7
#define RELAY_1_PIN            8
#define RELAY_2_PIN            9
#define CS_ETHERNET            10
#define SERVO_1_PIN            12   
#define RUN_LED_PIN            LED_BUILTIN    // 13


#define STEPPER_M1_PIN            22
#define STEPPER_M2_PIN            23
#define STEPPER_M3_PIN            24
#define STEPPER_SLEEP_PIN         25
#define STEPPER_STEP_PIN          26
#define STEPPER_DIR_PIN           27
#define STEPPER_ENABLE_PIN        28
#define STEPPER_RESET_PIN         29
#define OK_LED_PIN                30
#define ERROR_LED_PIN             31
#define BUTTON_1_PIN              32
#define BUTTON_2_PIN              33
#define DC_MOT_SLEEP_PIN          34


#define ANALOG_0                A0
#define ANALOG_1                A1
#define LIGHT_SENSOR            A2
#define POTENTIOMETER           A3

// A4 und A5 können mit dem IO Shield und UNO nicht verwendet werden,
// da die Pins für I2C verwendet werden.
// beim MEGA 2560 liegt der I2C Bus nicht auf A4, A5:
// die Pins wurden am Shield umgebogen und
// am mit MEGA2560 an SDA und SCL verbunden

#define ANALOG_RANDOM_SEED      A4   // not usable pin (SDA on UNO)
#define ANALOG_5                A5   // not usable pin (SCL on UNO)

#endif  // GROVE_H_
