//#define DEBUG

#include <avr/wdt.h>
#include "MeOrionMegamaik.h"
#include "Lalinea.h"
#include "Moduls.h"
#include "ShellCommands.h"



void setup() {
  maik.setup(&error);		
  panel.setup();

  Serial.begin(DEBUG_BAUD_RATE);
  LOGP_LN("----------RESET-------------");
  LOGP_LN(APP_INFO_STR);

#ifdef DEBUG_VERSION
#warning DEBUG Version
  LOGP_LN("WDT disable");
  wdt_disable();
#else
#warning RELEASE Version
  LOGP_LN("WDT enable");
  // Bootloader muss bei manchen Boards geflashed werden!
  // Bootloader muss den WDT ausschalten,
  // sonst belibt der WDT bei einem Reset haengen!
  wdt_enable(WDTO_8S);
#endif
	
  Serial1.begin(HCOM_BAUD_RATE);
  // analog Input is floating
  randomSeed(analogRead(ANALOG_IN_4_RANDOM_SEED));

  hostcom.setup();
  settings.setup();
  receiver.setup();
  pololu.setup();
  sonic.setup();
  encoder.setup();
  hcom.setup();
  commands.setup();
  LOGP_LN("Setup done");
}

void loop() {
  MOS_WDT_RESET();
  panel.loop();
  receiver.loop();
  line.loop();
  sonic.loop();
  encoder.loop();
  hostcom.loop();
  hcom.loop();
  follower.loop();
  man.loop();
  mshell.loop();
}
