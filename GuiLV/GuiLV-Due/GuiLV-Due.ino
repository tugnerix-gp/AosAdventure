//#define DEBUG

#include <watchdog.h>
#include <MaikOS_SD.h>
#include <MaikOS_NET.h>
#include "Modules.h"
#include "DisplayLV.h"

/*This function is called from init(). If the user does not provide
  this function, then the default action is to disable watchdog.
  This function has to be overriden, otherwise watchdog won't work !! */

/* called from init(): do nothing esle other than enable/disable WDT! */
void watchdogSetup(void) {
#ifdef DEBUG_VERSION
#warning DEBUG Version  
    watchdogDisable();
#else
#warning RELEASE Version  
    watchdogEnable(8000); // timeout in ms wird auf maximalen Wert (15996)? begrenzt
#endif
}

void setup() {
  delay(1000); // wait for stabilaize signals
  maik.setup(&error);
  maik_sd.setup(&sdcard, &syslog);
  maik_net.setup(&network, &mqttclient);
  panel.setup();
  panel.ok_off();

  // Open serial communications and wait for port to open:
  Serial.begin(DEBUG_BAUD_RATE);

  LOGP_LN("\n-----------RESET------------\n");

  // analog Input is floating
  //randomSeed(analogRead(ANALOG_RANDOM_SEED));
  
  sdcard.setup();
  mosrtc.setup();
  syslog.setup();
  if (SYSLOGP_INFO){
      SYSLOGP(APP_INFO_STR);
      SYSLOGP_END;
  }
  settings.setup();
  syslog.set_level(settings.app.syslog_level);
  commands.setup();
  network.setup();
  webserver.setup();
  telnet.setup();
  ntpclient.setup();
  mqttclient.setup();
  display.setup();
  panel.error_off();
  if (SYSLOGP_INFO){
      SYSLOGP("Setup done");
      SYSLOGP_END;
  }
}

void loop() {
  MOS_WDT_RESET();
  panel.loop();
  network.loop();
  webserver.loop();
  telnet.loop();
  ntpclient.loop();
  mqttclient.loop();
  mshell.loop();
  display.loop();
}
