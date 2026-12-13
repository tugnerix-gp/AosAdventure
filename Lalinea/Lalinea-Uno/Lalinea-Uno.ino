//#define DEBUG

#include <avr/wdt.h>
#include "MeOrion.h"
#include "Moduls.h"



void setup() {
  maik.setup(&error);		
  panel.setup();

  Serial.begin(DEBUG_BAUD_RATE);
  LOGP_LN("-----------RESET--------------");
  LOGP_LN(APP_INFO_STR);

#ifdef DEBUG_VERSION
#warning DEBUG Version
  LOGP_LN("WDT disable");
#else
#warning RELEASE Version
  LOGP_LN("WDT enable");
  // Bootloader muss bei manchen Boards geflashed werden!
  // Bootloader muss den WDT ausschalten,
  // sonst belibt der WDT bei einem Reset haengen!
  wdt_enable(WDTO_8S);
#endif
	
  // analog Input is floating
  //randomSeed(815);

  settings.setup();
  receiver.setup();
  sonic.setup();

  LOGP_LN("Setup done");
}

void loop() {
  MOS_WDT_RESET();
  panel.loop();
  receiver.loop();
  line.loop();
  sonic.loop();
  follower.loop();
  man.loop();
}
