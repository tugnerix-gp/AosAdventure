//#define DEBUG

#include <avr/wdt.h>
#include <MaikOS_NET.h>
#include "Grove.h"
#include "Modules.h"
#include "ShellCommands.h"


void setup() {
  delay(1000); // wait for stabilaize signals
  maik.setup(&error);
  maik_sd.setup(&sdcard, &syslog);
  maik_net.setup(&network, &mqttclient);
  panel.setup();

  // Open serial communications and wait for port to open:
  Serial.begin(DEBUG_BAUD_RATE);
  while (!Serial) {
    ; // wait for serial port to connect. Needed for native USB port only
  }

  LOGP_LN("\n-----------RESET-----------\n");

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
  randomSeed(analogRead(ANALOG_RANDOM_SEED));
  colorsensor.setup();
  
  sdcard.setup();
  mosrtc.setup(); // has to be called before syslog.setup() 
  syslog.setup();
  if (SYSLOGP_INFO){
      SYSLOGP(APP_INFO_STR);
      SYSLOGP_END;
  }
  settings.setup();
  syslog.set_level(settings.app.syslog_level);
  commands.setup();
  relay.setup();
  accelerometer.setup();
  humidity.setup();
  barometer.setup();
  rc_servo.setup();
  mos_stepper.setup();
  dc_motor.setup();
  network.setup();
  webserver.setup();
  telnet.setup();
  ntpclient.setup();
  mqttclient.setup();
  logger.setup();
  panel.error_off();
  panel.ok_blink();
  if (SYSLOGP_INFO){
      SYSLOGP("Setup done");
      SYSLOGP_END;
  }
}

void loop() {
  WDT_TRIGGER();
  panel.loop();
  mos_stepper.loop();
  accelerometer.loop();
  humidity.loop();
  barometer.loop();
  network.loop();
  webserver.loop();
  telnet.loop();
  ntpclient.loop();
  mqttclient.loop();
  display.loop();
  logger.loop();
  mshell.loop();
}
