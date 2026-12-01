#ifndef SDCARD_H_
#define SDCARD_H_

#include <MOS_SDCard.h>
#include "Application.h"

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
