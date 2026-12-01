#define DEBUG

#include "SdCard.h"

SDCard sdcard;

#define SPI_MODE SHARED_SPI
//#define SPI_MODE DEDICATED_SPI

SDCard::SDCard()
    :
    config(CS_SDCARD, SPI_MODE, SPI_CLOCK)
{
}


void SDCard::pinConfig()
{
    DEBUGP("Disabling SPI device on pin ");
    DEBUGP_VAR_LN(CS_ETHERNET);
    
    pinMode(CS_ETHERNET, OUTPUT);
    digitalWrite(CS_ETHERNET, HIGH);

    DEBUGP("SD chip select pin is: ");
    DEBUGP_VAR_LN(CS_SDCARD);

    pinMode(CS_SDCARD, OUTPUT);
    digitalWrite(CS_SDCARD, HIGH);
}


void SDCard::setup()
{
    pinConfig();
    MOS_SDCard::setup(&config);
    addCommands();
}
