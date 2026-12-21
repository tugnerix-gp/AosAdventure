#ifndef SDCARD_H_
#define SDCARD_H_

#include <MOS_SDCard.h>
#include "Application.h"

#define SPI_CLOCK SD_SCK_MHZ(2) // 8 MHz Standard, 2MHz with Jumperwires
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


#endif
