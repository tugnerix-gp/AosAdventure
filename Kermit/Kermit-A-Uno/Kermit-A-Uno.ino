//#define DEBUG

#include <Wire.h>
#include <avr/wdt.h>
#include <MaikOS.h>
#include "Kermit-Sensor.h"
#include "Moduls.h"
#include "ShellCommands.h"


void setup() {
  maik.setup(&error);
  panel.setup();

  // Open serial communications and wait for port to open:
  Serial.begin(DEBUG_BAUD_RATE);
  while (!Serial) {
    ; // wait for serial port to connect. Needed for native USB port only
  }

  LOGP_LN("\n------------------------\n");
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
  Wire.begin();
  Wire.setWireTimeout(3000, true); // Bricht hängende I2C-Transfers nach 3 ms ab und resettet den Bus

  // analog Input is floating
  randomSeed(815);

  SoftSerial.begin(SOFT_BAUD_RATE);

  hostcom.setup();
  relay.setup();
  humidity.setup();
  barometer.setup();
  panel.error_off();
  commands.setup();

  LOGP_LN("Setup done!");
}

void loop() {
  WDT_TRIGGER();
  panel.loop();
  humidity.loop();
  barometer.loop();
  hostcom.loop();
  mshell.loop();
}
