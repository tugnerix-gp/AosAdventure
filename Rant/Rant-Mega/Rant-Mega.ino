//#define DEBUG

#include <avr/wdt.h>
#include <MaikOS_SD.h>
#include <MaikOS_NET.h>

#include "Application.h"
#include "ControlPanel.h"
#include "Error.h"
#include "SdCard.h"
#include "Settings.h"
#include "ShellCommands.h"
#include "Syslog.h"
#include "RTC.h"
#include "Network.h"
#include "Webserver.h"
#include "NtpClient.h"
#include "MqttClient.h"
#include "Modules.h"
#include "Rant.h"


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

  LOGP_LN("\n-------RESET----------\n");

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
  mgui.setup();
  mgui.set_screen(&screen_home);
  network.setup();
  webserver.setup();
  telnet.setup();
  ntpclient.setup();
  mqttclient.setup();
  rant.setup();
  panel.error_off();
  panel.ok_off();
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
  rant.loop();
  commands.loop();
}
