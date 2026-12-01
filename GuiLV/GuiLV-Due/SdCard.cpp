#define DEBUG

#include "Modules.h"


#define SPI_MODE SHARED_SPI
//#define SPI_MODE DEDICATED_SPI

#define SPI_CLOCK SD_SCK_MHZ(8) // ETH shild not fount when set to 16 MHz ?


SDCard::SDCard()
    :
    config(CS_SDCARD, SPI_MODE, SPI_CLOCK)
{
}


void SDCard::pinConfig()
{
    DEBUGP("Disable ETH SPI, CS on pin: ");
    DEBUGP_VAR_LN(CS_ETHERNET);
    
    pinMode(CS_ETHERNET, OUTPUT);
    digitalWrite(CS_ETHERNET, HIGH);

    DEBUGP("Enable SD Card SPI, CS on pin: ");
    DEBUGP_VAR_LN(config.csPin);

    pinMode(config.csPin, OUTPUT);
    digitalWrite(config.csPin, HIGH);
}


void SDCard::setup()
{
    pinConfig();
    MOS_SDCard::setup(&config);
    addCommands();
}
