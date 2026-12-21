//#define DEBUG

#include <avr/wdt.h>
#include "MeOrionMegamaik.h"
#include "Lalinea.h"
#include "Moduls.h"
#include "ShellCommands.h"



void setup() {
  // es ist wichtig wdt_disable() auch vor wdt_enable() auszufuehren
  // denn es setzt einen möglichewrweise aktiven WDT sauber zurück  
  wdt_disable(); 
#ifdef DEBUG_VERSION
#warning DEBUG Version
#else
#warning RELEASE Version
  // Bootloader muss bei manchen Boards geflashed werden!
  // Bootloader muss den WDT ausschalten,
  // sonst bleibt der WDT bei einem Reset haengen!
  wdt_enable(WDTO_8S);
#endif

  Serial.begin(DEBUG_BAUD_RATE);
  LOGP("\n\n---START---\n");
  LOGP_LN(APP_INFO_STR);

  maik.setup(&error);		
  panel.setup();

  Serial1.begin(HCOM_BAUD_RATE);
  // analog Input is floating
  randomSeed(analogRead(ANALOG_IN_4_RANDOM_SEED));

  hostcom.setup();
  settings.setup();
  receiver.setup();
  pololu.setup();
  sonic.setup();
  encoder.setup();
  commands.setup();
  LOGP("Setup done, millis = ");
  LOGP_VAR_LN(millis());
}

void loop() {
  MOS_WDT_RESET();
  panel.loop();
  receiver.loop();
  line.loop();
  sonic.loop();
  encoder.loop();
  hostcom.loop();
  follower.loop();
  man.loop();
  mshell.loop();
}
