#ifndef ESP_12E_MODULE_H_
#define ESP_12E_MODULE_H_

#define BOARD_NAME      "NodeMCU 1.0 (ESP 12E Module)"  // max 31 Zeichen!


#define D0   16
#define D1    5
#define D2    4
#define D3    0
#define D4    2
#define D5   14
#define D6   12
#define D7   13
#define D8   15
#define D9    3
#define D10   1

#define HSPI_CS0         D0   // GPIO16, D0 ... Wake, no PWM, no I2C
//                       D1   // GPIO5, D1 ... Software I2C SCL
//                       D2   // GPIO4, D2 ... Software I2C SDA, PWM
#define FLASH_BUTTON     D3   // GPIO0, D3 ... Flash Button,
                              //               muss beim Start auf HIGH liegen oder unbeschaltet sein 
#define RUN_LED_PIN      LED_BUILTIN // GPIO2, D4,
                                     // muss beim Start auf HIGH liegen oder unbeschaltet sein 
#define HSPI_CLK         D5   // GPIO14, D5
#define HSPI_MISO        D6   // GPIO12, D6
#define HSPI_MOSI        D7   // GPIO13, D7
#define HSPI_SS          D8   // GPIO15, D8,  kann nicht als CS (Output) verwendet werden,
                              // muss beim Start auf LOW gezogen werden ! 
#define UART0_RX         D9   // GPIO3, D9 ... Uart Rx, USB Connection
#define UART0_TX         D10  // GPIO1, D10 ... Uart Tx, USB Connection

// GPIO6 - GPIO11 ... internal use, spi flash connection

#define SOFT_UART_RX D1
#define SOFT_UART_TX D2

#define SOFT_I2C_SCL D1
#define SOFT_I2C_SCA D2

#define CS_SDCARD    HSPI_CS0 


#endif
