#ifndef MOS_BOARDS_H_
#define MOS_BOARDS_H_

#if (defined ARDUINO_ARCH_AVR)
#define MOS_AVR
#elif (defined ARDUINO_ARCH_SAM)
#define MOS_ARM
#elif (defined ARDUINO_ARCH_RENESAS)
#define MOS_R4
#elif (defined ESP8266)
#define MOS_ESP
#elif (defined ESP32)
#define MOS_ESP32
#elif (defined ARDUINO_ARCH_RP2040)
#define MOS_RP2040
#elif (defined ARDUINO_ARCH_STM32)
#define MOS_STM32
#elif (defined ARDUINO_ARCH_STM32F1)
#define MOS_MAPLE
#else
#error Architecture not supported!
#endif

#if (defined MOS_R4)
#if (defined ARDUINO_UNOR4_WIFI)
#define USE_WIFI
#elif (defined ARDUINO_MINIMA)
#define USE_ETHERNET
#endif
#endif


#if (defined MOS_RP2040)
#if (defined(ARDUINO_RASPBERRY_PI_PICO_W) || defined(ARDUINO_RASPBERRY_PI_PICO_2W))
#define USE_WIFI
#else
#define USE_ETHERNET
#endif
#endif


#if (defined MOS_AVR) || (defined MOS_ARM) || (defined MOS_STM32) || (defined MOS_MAPLE)
#define USE_ETHERNET
#endif

#if (defined MOS_ESP) || (defined MOS_ESP32)   
#define USE_WIFI
#endif

#if (defined MOS_ESP) || (defined MOS_ESP32)  || (defined MOS_RP2040) 
#if (defined USE_WIFI)
#define BS_LWIP_STACK
#define BS_NTP_CLIENT
#endif
#define BS_EEPROM_SIM
#endif

#if (defined MOS_AVR) || (defined MOS_R4)
#define HAVE_EEPROM
#endif

#if (defined MOS_R4)
#define F(x) x      
#endif

#endif // MOS_BOARDS_H_
