#ifndef RP_PICO_H_
#define RP_PICO_H_

#define MOS_BOARD_NAME      "Raspberry Pi Pico"  // max 31 Zeichen!

#define GP0         0     // UART0_TX
#define GP1         1     // UART0_RX
#define GP2         2
#define GP3         3
#define GP4         4
#define GP5         5
#define GP6         6
#define GP7         7
#define GP8         8
#define GP9         9
#define GP10        10
#define GP11        11
#define GP12        12
#define GP13        13
#define GP14        14
#define GP15        15
#define GP16        16
#define GP17        17
#define GP18        18
#define GP19        19
#define GP20        20
#define GP21        21
#define GP22        22

#define ADC0        26
#define ADC1        27
#define ADC2        28

#define I2C0_SDA         GP4
#define I2C0_SCL         GP5

#define UART1_TX         GP8
#define UART1_RX         GP9

#define SPI0_MISO        GP16
#define SPI0_CS          GP17
#define SPI0_SCK         GP18
#define SPI0_MOSI        GP19

#define RUN_LED_PIN      LED_BUILTIN 
#define CS_ETHERNET      SPI0_CS
#define CS_SDCARD        GP22

#endif
