#ifndef MOS_OPTIONS_H_
#define MOS_OPTIONS_H_

// Version
//========

/* Uncomment to build debug version
 * or comment it out to build release version.
 */
//#define DEBUG_VERSION

// Application
//============

/* Select one application, select default application
 * if you do not compile for a special application listed below.
 */
#define APP_DEFAULT      // Default Application
//#define APP_LALINEA      // Line following Robot
//#define APP_RUDOLF       // LED Pixel Matrix Display
//#define APP_KERMIT       // Weather Station
//#define APP_RANT         // Random Number Generator
//#define APP_JAMES        // Access and Time Control
//#define APP_PROXI        // CNC Control
//#define APP_POPCORN      // Programmable Logic Controller


// Network
//========

/* Arduino (AVR?) does not work very well with dns.
 * So the use of ip addresses instead of urls is recommended.
 * To save ram, you can disable the URL configuration.
 * Uncomment to enable URL configuration for NTP and MQTT server connections
 */
#define USE_SERVER_URL

/* Select the used Ethernet Chip
 */

/* Wiznet 5100, 5500 Chips
 * Arduino Ethernet Shield 1 or 2(Wiznet 5100), Wiznet 5500 Modul
 * The Wiznet Chip also handles TCP/IP sockets and can be
 * used with less resources than the ENC28J60 chip.
 * It can be used with UNO R3 but extremly limited.
 * MaikOS basic APP binary with SD Card and Network Support needs around 100kB Flash.
 * So I recommend at least Arduino Mega if you want to use Networking.
 * Use this chip for Arduino Mega + Due, STM32 Boards  
 */ 
#define ETH_WIZNET

/* ENC28J60 Chip
 * ENC28J60 Modul
 * The ENC28J60 Chip handles only Ethernet and TCP/IP sockets must
 * be handelt in software. So it needs more recources as the Wiznet chips
 * and best is to use it with LwIP Stack for example with the ESP core.
 * It can not be used with Arduino UNO R3 as it runs out of flash.
 * It can be used with Arduino Mega but I do not recommend it,
 * as the Arduino Mega has only 8K ram, use Wiznet instead!
 * It can not be used with Arduino Due and STM32 ARM Boards,
 * even if they have enough ram.
 * The EthernetENC lib does not work correctly with this boards.
 * It does not allways connect, gets slow and stuck.
 */
//#define ETH_ENC


#endif



