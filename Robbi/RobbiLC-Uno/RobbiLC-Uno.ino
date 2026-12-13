
#include <avr/wdt.h>
#include <Arduino.h>
#include "Application.h"
#include "Error.h"
#include "ControlPanel.h"
#include "ShellCommands.h"
#include "Settings.h"
#include "M_ServoControl.h"
#include "DC_Motor.h"
#include "Joystick.h"


void setup() {
  maik.setup(&error);
  panel.setup();

  // Open serial communications and wait for port to open:
  Serial.begin(DEBUG_BAUD_RATE);
  while (!Serial) {
    ; // wait for serial port to connect. Needed for native USB port only
  }

  LOGP_LN("\n----------RESET----------\n");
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
  settings.setup();
  commands.setup();
  servocontrol.setup();
  joystick.setup();
  dc_motor.setup();
  LOGP_LN("Setup done!");
}

void loop() {
  MOS_WDT_RESET();
  servocontrol.loop();
  joystick.loop();
  panel.loop();
  mshell.loop();
}
