//#define DEBUG

#include <DebugPrint.h>
#include "Modules.h"

#define SPI_MODE SHARED_SPI
//#define SPI_MODE DEDICATED_SPI

SDCard::SDCard()
    :
    config(SD_CS_PIN, SPI_MODE, SPI_CLOCK)
{
}


void SDCard::pinConfig()
{
    DEBUGP("SD chip select pin is: ");
    DEBUGP_VAR_LN(config.csPin);

    pinMode(SD_CS_PIN, OUTPUT);
    digitalWrite(SD_CS_PIN, HIGH);
}


void SDCard::setup()
{
    pinConfig();
    MOS_SDCard::setup(&config);
    addCommands();
}
