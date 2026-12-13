
#include <WDT.h>
#include <MaikOS_SD.h>
#include <MaikOS_NET.h>
#include "Modules.h"
#include "SdCard.h"

void setup() {
    // Beide CS-Pins vor dem ersten SPI-Zugriff sicher deaktivieren:
    pinMode(CS_ETHERNET, OUTPUT);
    digitalWrite(CS_ETHERNET, HIGH); // W5500 CS aus
    pinMode(CS_SDCARD, OUTPUT);
    digitalWrite(CS_SDCARD, HIGH);  // SD-Karte CS aus
    delay(1000); // wait for stabilaized signals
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
#else
#warning RELEASE Version
    LOGP_LN("WDT enable");
    //WDT.begin(5592); // max value = 5592: zu kurz! Programm resetiert! TODO
#endif
    //randomSeed(815);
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
}
