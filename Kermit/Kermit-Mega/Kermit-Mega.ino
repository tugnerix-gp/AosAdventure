//#define DEBUG

#include <avr/wdt.h>
#include <MaikOS_SD.h>
#include <MaikOS_NET.h>
#include "Moduls.h"
#include "ShellCommands.h"


void setup() {

  pinMode(W5500_RST, OUTPUT);
  digitalWrite(W5500_RST, LOW);  // W5500 hart zurücksetzen
  delay(200);
  digitalWrite(W5500_RST, HIGH); // W5500 wieder aktivieren
  delay(200);                    // Warten, bis der W5500-Quarz stabil schwingt
  // Danach erst Ethernet.begin(...) aufrufen!
  maik.setup(&error);
  maik_sd.setup(&sdcard, &syslog);
  maik_net.setup(&network, &mqttclient);
  panel.setup();

  // Open serial communications and wait for port to open:
  Serial.begin(DEBUG_BAUD_RATE);

  LOGP_LN("\n----------RESET------------\n");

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
  //analog Input is floating
  randomSeed(analogRead(ANALOG_RANDOM_SEED));
  Wire.begin();
  Wire.setWireTimeout(3000, true); // Bricht hängende I2C-Transfers nach 3 ms ab und resettet den Bus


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
  relay.setup();
  humidity.setup();
  barometer.setup();
  network.setup();
  webserver.setup();
  telnet.setup();
  ntpclient.setup();
  mqttclient.setup();
  logger.setup();
  panel.error_off();
  panel.ok_off();
  if (SYSLOGP_INFO){
      SYSLOGP("Setup done");
      SYSLOGP_END;
  }
}

void loop() {
  WDT_TRIGGER();
  panel.loop();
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
