#ifndef ESP32_DEV_MODULE_H_
#define ESP32_DEV_MODULE_H_

#define BOARD_NAME       "ESP32 Dev Module"


#define GPIO0    0       // ADC2-1, BOOT HIGH 
#define GPIO1    1       // U0-TX, BOOT OUT
#define GPIO2    2       // ADC2-2, BOOT HIGH
#define GPIO3    3       // U0-RX, BOOT OUT
#define GPIO4    4       // ADC2-0, BOOT HIGH
#define GPIO5    5       // VSPI-SS, BOOT HIGH, OUT
//#define GPIO6    6     // SPI-CLK, integriertes Flash, do not use
//#define GPIO7    7     // SPI-D0,  integriertes Flash, do not use
//#define GPIO8    8     // SPI-D1,  integriertes Flash, do not use
//#define GPIO9    9     // SPI-D2,  integriertes Flash, do not use
//#define GPIO10   10    // SPI-D3,  integriertes Flash, do not use
//#define GPIO11   11    // SPI-CMD, integriertes Flash, do not use
#define GPIO12   12      // ADC2-5, HSPI-MISO, BOOT LOW
#define GPIO13   13      // ADC2-4, HSPI-MOSI
#define GPIO14   14      // ADC2-6, HSPI-CLK, BOOT OUT
#define GPIO15   15      // ADC2-3, HSPI-SS,  BOOT HIGH, OUT
#define GPIO16   16      // U2-RX
#define GPIO17   17      // U2-TX
#define GPIO18   18      // VSPI-CLK
#define GPIO19   19      // VSPI-MISO
//#define GPIO20   20
#define GPIO21   21      // IC21-DA
#define GPIO22   22      // IC21-CL
#define GPIO23   23      // VSPI-MOSI
//#define GPIO24   24
#define GPIO25   25      // ADC2-8, DAC1
#define GPIO26   26      // ADC2-9, DAC2 
#define GPIO27   27      // ADC2-7
//#define GPIO28   28
//#define GPIO29   29
//#define GPIO30   30
//#define GPIO31   31
#define GPIO32   32      // ADC1-4
#define GPIO33   33      // ADC1-5 
#define GPI34   34    // ADC1-6
#define GPI35   35    // ADC1-7
#define GPI36   36    // ADC1-0
//#define GPI37   37
//#define GPI38   38
#define GPI39   39    // ADC1-3


// GPIO0 - GPIO33     Digital In/Out ports, all support PWM
// GPI34 - GPI39      Digital Input ports
// ADC1, ADC2         Analog Input 12 bits, 0 - 3.3V              
// DAC1, DAC2         Analog Output 8 bits, 0 - 3.3V

/*
  The ESP32 integrates 4 SPI peripherals: SPI0, SPI1, SPI2 (commonly referred to as HSPI),
  and SPI3 (commonly referred to as VSPI).

  SP0 and SP1 are used internally to communicate with the built-in flash memory,
  and you should not use them for other tasks.

  You can use HSPI and VSPI to communicate with other devices.
  HSPI and VSPI have independent bus signals, and each bus can drive up to three SPI slaves.
*/

// BOOT HIGH/LOW (muss beim Booten HIGH/LOW sein)
// kann nur als Digitaler Output(PWM) verwendet werden
// BOOT OUT (gibt beim Booten Signal aus) kann nur als Digitaler Input verwendet werden

#define VSPI_CLK      GPIO18
#define VSPI_MISO     GPIO19
#define VSPI_MOSI     GPIO23

//#define HSPI
#ifdef HSPI
#define HSPI_MISO     GPIO12   //BOOT LOW
                               //boot fails if pulled high, strapping pin 
#define HSPI_MOSI     GPIO13   
#define HSPI_CLK      GPIO14   //BOOT OUT
                               //outputs PWM signal at boot
#endif

#define IC2_DATA      GPIO21
#define IC2_CLK       GPIO22

#define UART_RX       GPIO16
#define UART_TX       GPIO17

#define ADC1_0        GPI36
#define ADC1_3        GPI39
#define ADC1_6        GPI34
#define ADC1_7        GPI35

#define DAC1          GPIO25
#define DAC2          GPIO26

//#define D0            GPIO0    //BOOT HIGH, Pull Up, do not use,
                               //connected with BOOT Button,
                               //outputs PWM signal at boot, must be LOW to enter flashing mode
//#define D1            GPIO1    //BOOT OUT,  do not use, debug output at boot (TX)
#define DO_2          GPIO2    //Pull Down,
                               //connected to on-board LED,
                               //must be left floating or LOW to enter flashing mode
//#define D3            GPIO3    //BOOT OUT, do not use, HIGH at boot (RX) 
#define D4            GPIO4    // OK 
#define D5            GPIO5    //VSPI-SS, outputs PWM signal at boot, strapping pin

#ifndef HSPI
#define DO_12         GPIO12   //HSPI-MISO, BOOT LOW
                               //boot fails if pulled high, strapping pin 
#define D13           GPIO13   // OK, HSPI-MOSI
#define D14           GPIO14   //HSPI-CLK, BOOT OUT
                               //outputs PWM signal at boot
#endif

#define D15           GPIO15   //HSPI-SS, BOOT OUT
                               //outputs PWM signal at boot, strapping pin
#define D27           GPIO27
#define D32           GPIO32
#define D33           GPIO33

#define LED_BUILTIN   DO_2

#define RUN_LED_PIN   LED_BUILTIN

#define SOFT_UART_TX  GPIO1
#define SOFT_UART_RX  GPIO3

#define CS_SDCARD     D5


#endif
