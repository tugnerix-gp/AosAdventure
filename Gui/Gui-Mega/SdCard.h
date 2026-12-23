#ifndef SDCARD_H_
#define SDCARD_H_

#include <MOS_SDCard.h>
#include "Application.h"

#define SPI_CLOCK SD_SCK_MHZ(8)  // 8MHz Standard, 2MHz fuer lange Jumperwire Verbindung
//#define SPI_CLOCK SD_SCK_MHZ(16)

#define DISABLE_CS_PIN CS_ETHERNET
#define SD_CS_PIN CS_SDCARD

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
