#ifndef APPLICATION_H_
#define APPLICATION_H_

#include <DebugPrint.h>
#include <SyslogPrint.h>

#ifndef APP_DEFAULT
#error wrong APP defined
#endif

#include <Olimexino-STM32_Maple_R3.h>


enum APP_E_NUM {
    E_NUM_APPLICATION = E_NUM_APP,
};

#define SPI1_CS_SDCARD         D4
#define SPI1_CS_ETHERNET       D10

#define LED_BUILTIN_1          D13 // LED 1
#define LED_BUILTIN_2          D3  // LED 2
#define RUN_LED_PIN            LED_BUILTIN_2

#define SPI2_CS_SDCARD         D25
#define SPI2_CS_ETHERNET       D31
#define SPI2_SCLK              D32
#define SPI2_MISO              D33
#define SPI2_MOSI              D34 

// Default SPI device wurde im BSP fuer alle Boards auf SPI (2) umgestellt.

#define CS_SDCARD              SPI2_CS_SDCARD
#define CS_ETHERNET            SPI2_CS_ETHERNET

#endif  // APPLICATION_H_
