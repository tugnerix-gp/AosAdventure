#ifndef OLIMEXINO_STM32_MAPLE_R3_H_
#define OLIMEXINO_STM32_MAPLE_R3_H_

/* Die Standard SPI Schnittstelle ist im Core(Board Support Package)
 * fix auf SPI(1) festgelegt.
 * Beim Olimex Board ist die SD Karte auf SPI(2) gelegt.
 * Daher wurde die Standard SPI Schnittstelle auf SPI(2) geändert.
 * Diese Änderung gilt für alle Boards im Core. 
 */

#define BOARD_NAME   "Olimexino-STM32 (Maple R3)"

#endif
