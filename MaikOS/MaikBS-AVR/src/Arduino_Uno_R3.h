#ifndef ARDUINO_UNO_R3_H_
#define ARDUINO_UNO_R3_H_

#define BOARD_NAME   "Arduino Uno R3"

// wird das Ethernetshield, ETH Adapter, SD Adapter, am UNO verwendet,
// können die SPI Pins (11, 12, 13) nicht als IO verwendet werden!

/*
 * Generell sind aber:
 * *Ethernet,
 * *SD Card,
 * *TFT Display, LED Pixel Strip
 * mit dem UNO wegen zu wenig RAM und Flash
 * nur sehr eingeschränkt bis gar nicht verwendbar
 * und es wird dringend von der Verwendung abgeraten!
 */

#define SER_RX                  0        // serial debug, programm
#define SER_TX                  1        // serial debug, programm
#define EXT_INT                 2        // not used, keep it free

#define IC2_SDA                 A4
#define IC2_SCL                 A5


#endif
