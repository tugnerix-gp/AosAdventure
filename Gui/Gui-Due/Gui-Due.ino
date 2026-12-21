//#define DEBUG

#include <watchdog.h>
#include <MaikOS_SD.h>
#include <MaikOS_NET.h>
#include "Modules.h"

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
  digitalWrite(CS_ETHERNET, HIGH); // HIGH vor Output  
  pinMode(CS_ETHERNET, OUTPUT); 
  digitalWrite(CS_SDCARD, HIGH); // HIGH vor Output
  pinMode(CS_SDCARD, OUTPUT);
  pinMode(RESET_LCD, OUTPUT);
  pinMode(W5500_RST, OUTPUT);
  digitalWrite(RESET_LCD, LOW); // Reset LCD
  digitalWrite(W5500_RST, LOW);  // W5500 hart zurücksetzen
  delay(200);
  digitalWrite(W5500_RST, HIGH); // W5500 wieder aktivieren
  digitalWrite(RESET_LCD, HIGH);
  delay(200);                    // Warten, bis der W5500-Quarz stabil schwingt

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
  MOS_WDT_RESET();
  mosrtc.setup();
  syslog.setup();
  if (SYSLOGP_INFO){
      SYSLOGP(APP_INFO_STR);
      SYSLOGP_END;
  }
  settings.setup();
  syslog.set_level(settings.app.syslog_level);
  commands.setup();
  mgui.setup();
  mgui.set_screen(&screen_home);
  network.setup();
  webserver.setup();
  MOS_WDT_RESET();
  telnet.setup();
  ntpclient.setup();
  mqttclient.setup();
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
  mgui.loop();
}
