#ifndef ESP32_C3_DEV_MODULE_H_
#define ESP32_C3_DEV_MODULE_H_

#define BOARD_NAME       "ESP32 C3 Dev Module"


#define GPIO0    0       // GPIO0, ADC1_0 
#define GPIO1    1       // GPIO1, ADC1_1
#define GPIO2    2       // GPIO2, ADC1_2, BOOT must be HIGH
#define GPIO3    3       // GPIO3, ADC1_3
#define GPIO4    4       // GPIO4, ADC1_4, FSPI_SCK, JTAG_MTMS
#define GPIO5    5       // GPIO5, ADC2_0, FSPI_MISO, JTAG_MTDI
#define GPIO6    6       // GPIO6, FSPI_MOSI, JTAG_MTCK
#define GPIO7    7       // GPIO7, FSPI_SS, JTAG_MTDO
#define GPIO8    8       // GPIO8, LOG, RGB_LED, BOOT must be HIGH
#define GPIO9    9       // GPIO9, BOOT, do not use
#define GPIO10   10      // GPIO10, FSPI_CS0

#define GPIO18   18      // GPIO18, USB_D-
#define GPIO19   19      // GPIO19, USB_D+
#define GPIO20   20      // GPIO20, U0_RX, Serial Debug, Programm, do not use 
#define GPIO21   21      // GPIO21, U0_TX, Serial Debug, Programm, do not use

#define ADC1_0   GPIO0
#define ADC1_1   GPI01
#define ADC1_2   GPI02
#define ADC1_3   GPI03

#define FSPI_SCK      GPIO4
#define FSPI_MISO     GPIO5
#define FSPI_MOSI     GPIO6
#define FSPI_SS       GPIO7


#define RGB_LED       BUILTIN_LED //GPIO8
#define RUN_LED_PIN   GPIO0
#define CS_SDCARD     FSPI_SS  // Achtung, CS muss an GND?,
                               // sonst funktioniert SDCARD nicht richtig!


#endif
