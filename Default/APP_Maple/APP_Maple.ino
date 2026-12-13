//#define DEBUG

#include <libmaple/iwdg.h>
#include <MaikOS_SD.h>
#include <MaikOS_NET.h>
#include "Modules.h"

void setup() {
  delay(1000); // wait for stabilaize signals
  maik.setup(&error);
  maik_sd.setup(&sdcard, &syslog);
  //maik_net.setup(&network, &mqttclient);
  maik_net.setup(&network, NULL);
  panel.setup();

  // Open serial communications and wait for port to open:
  Serial.begin(DEBUG_BAUD_RATE);

  LOGP_LN("\n---------RESET------------\n");

  // analog Input is floating
  //randomSeed(815);
#ifdef DEBUG_VERSION
#warning DEBUG_VERSION
  LOGP_LN("Disable WDT");
#else
#warning RELEASE_VERSION
  LOGP_LN("Enable WDT");
  iwdg_init(IWDG_PRE_32, 8000);
#endif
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
  //webserver.setup();
  telnet.setup();
  ntpclient.setup();
  //mqttclient.setup();
  if (SYSLOGP_INFO){
      SYSLOGP("Setup done");
      SYSLOGP_END;
  }
}

void loop() {
  MOS_WDT_RESET();
  panel.loop();
  network.loop();
  //webserver.loop();
  telnet.loop();
  ntpclient.loop();
  //mqttclient.loop();
  mshell.loop();
}
