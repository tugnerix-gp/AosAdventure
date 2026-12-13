//#define DEBUG

#include <IWatchdog.h>
#include <MaikOS_SD.h>
#include <MaikOS_NET.h>
#include "Modules.h"


void setup() {
  delay(1000); // wait for stabilaize signals
  maik.setup(&error);
  maik_sd.setup(&sdcard, &syslog);
#if !defined BLUEPILL/home/maik/Arduino/AosAdventure/MaikOS/trunk/MaikOS-NET/src/EthService.cpp
  maik_net.setup(&network, &mqttclient);
#else
  maik_net.setup(&network, NULL);
#endif
  panel.setup();

  // Open serial communications and wait for port to open:
  Serial.begin(DEBUG_BAUD_RATE);

  LOGP_LN("\n----------RESET-----------\n");

  // analog Input is floating
  //randomSeed(815);
#ifdef DEBUG_VERSION
#warning DEBUG_VERSION
  LOGP_LN("Disable WDT");
#else
#warning RELEASE_VERSION
  LOGP_LN("Enable WDT");
  IWatchdog.begin(8000000);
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
  telnet.setup();
  ntpclient.setup();
#if !defined BLUEPILL
  webserver.setup();
  mqttclient.setup();
#endif
  if (SYSLOGP_INFO){
      SYSLOGP("Setup done");
      SYSLOGP_END;
  }
}

void loop() {
  MOS_WDT_RESET();
  panel.loop();
  network.loop();
  telnet.loop();
  ntpclient.loop();
  mshell.loop();
#if !defined BLUEPILL
  webserver.loop();
  mqttclient.loop();
#endif
}
