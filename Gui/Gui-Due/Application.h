#ifndef APPLICATION_H_
#define APPLICATION_H_

#include <DebugPrint.h>
#include <SyslogPrint.h>

#ifndef APP_DEFAULT
#error wrong APP defined
#endif

#include <Arduino_Due.h>


enum APP_E_NUM {
    E_NUM_APPLICATION = E_NUM_APP,
};

#define RUN_LED_PIN            LED_BUILTIN    // 13

#define OK_LED_PIN                30
#define ERROR_LED_PIN             31
#define CS_SDCARD                 32
#define CS_ETHERNET               33
#define W5500_RST                 34
#define RESET_LCD                 35

// A4 und A5 können mit dem IO Shield und UNO nicht verwendet werden,
// da die Pins für I2C verwendet werden.
// beim MEGA 2560 liegt der I2C Bus nicht auf A4, A5:
// die Pins wurden am Shield umgebogen und
// am mit MEGA2560 an SDA und SCL verbunden

#define ANALOG_RANDOM_SEED      A4   // not usable pin (SDA on UNO)
#define ANALOG_5                A5   // not usable pin (SCL on UNO)

#endif  // APPLICATION_H_
