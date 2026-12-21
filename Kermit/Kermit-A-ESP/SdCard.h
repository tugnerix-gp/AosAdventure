#ifndef SDCARD_H_
#define SDCARD_H_

#include <MOS_SDCard.h>
#include "Kermit-Wifi.h"

#define SPI_CLOCK SD_SCK_MHZ(2) //Standard 8MHz; Mit Jumperwire: 2MHz
//#define SPI_CLOCK SD_SCK_MHZ(16)

#define SD_CS_PIN  CS_SDCARD


class SDCard : public MOS_SDCard
{
  private:
    SdSpiConfig config;
    void pinConfig();

  public:
    SDCard();
    void setup();
};


extern SDCard sdcard;

#endif
