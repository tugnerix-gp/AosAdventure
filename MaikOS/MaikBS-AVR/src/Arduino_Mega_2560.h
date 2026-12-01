#ifndef ARDUINO_MEGA_2560_H_
#define ARDUINO_MEGA_2560_H_

#define BOARD_NAME   "Arduino Mega 2560"

// wird das Ethernetshield am UNO verwendet,
// können die SPI Pins (11, 12, 13) nicht verwendet werden!
// wird es hingegen mit dem Mega2560 verwendet,
// können die Pins (11, 12, 13) verwendet werden!
// Das Ethernet Shield verwendet die ICSP Pins,
// diese sind am Shield nicht mit den Pins 11 bis 13 verbunden!


#define SER_RX                  0        // serial debug, programm
#define SER_TX                  1        // serial debug, programm
#define EXT_INT                 2        // not used, keep it free

// A0 und A1 können mit dem Ethernet Shield nicht verwendet werden da sie
// mit Pull Up auf +5V oder auch GND liegen.
// sie werden für CARD_PROTECT oder CARD_DETECT verwendet
// um sie zu deaktivieren müssen die Pins am Ethernet Shield umgebogen werden
#define SD_CARD_WP              A0 // deaktiviert
#define SD_CARD_DETECT          A1 // deaktiviert


#endif
