#ifndef ARDUINO_UNO_R4_MINIMA_H_
#define ARDUINO_UNO_R4_MINIMA_H_

#define BOARD_NAME   "Arduino Uno R4 Minima"

// wird das Ethernetshield, ETH Adapter, SD Adapter, am UNO verwendet,
// können die SPI Pins (11, 12, 13) nicht als IO verwendet werden!

#define SER_RX                  0        // serial debug, programm
#define SER_TX                  1        // serial debug, programm
#define EXT_INT                 2        // not used, keep it free

#define IC2_SDA                 A4
#define IC2_SCL                 A5


#endif
