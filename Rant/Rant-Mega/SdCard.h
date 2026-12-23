#ifndef SDCARD_H_
#define SDCARD_H_

#include <MOS_SDCard.h>
#include "Application.h"

#define SPI_CLOCK SD_SCK_MHZ(2)  // 8MHz Standard, 2MHz fuer lange Jumperwire Kabel
//#define SPI_CLOCK SD_SCK_MHZ(16)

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
