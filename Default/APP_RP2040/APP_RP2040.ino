//#define DEBUG

#include <MaikOS_SD.h>
#include <MaikOS_NET.h>
#include "Modules.h"

void setup(void) {
    char stack;
    // Beide CS-Pins vor dem ersten SPI-Zugriff sicher deaktivieren:
    pinMode(CS_ETHERNET, OUTPUT);
    digitalWrite(CS_ETHERNET, HIGH); // W5500 CS aus
    pinMode(CS_SDCARD, OUTPUT);
    digitalWrite(CS_SDCARD, HIGH);  // SD-Karte CS aus
    delay(1000); // wait for stable signals
    maik.setup(&error);
    maik_sd.setup(&sdcard, &syslog);
    maik_net.setup(&network, &mqttclient);
    panel.setup();
    panel.stackStart(&stack);
    Serial.begin(DEBUG_BAUD_RATE);
    Serial.setDebugOutput(false);
    LOGP_LN("\n------------RESET--------------\n");

#ifdef DEBUG_VERSION
#warning DEBUG Version
    LOGP_LN("Disbale WDT");
#else
#warning RELEASE Version
    LOGP_LN("Enable WDT");
    rp2040.wdt_begin(8000); // kann nicht ausgeschaltet werden!
#endif    

    sdcard.setup();
    yield();
    syslog.setup();
    if (SYSLOGP_INFO){
        SYSLOGP(APP_INFO_STR);
        SYSLOGP_END;
    }
    yield();
    settings.setup();
    yield();
    syslog.set_level(settings.app.syslog_level);
    commands.setup();
    yield(); 
    //ntpclient.setup();
    network.setup();
    yield();
    webserver.setup();
    yield();
    telnet.setup();
    yield();
    mqttclient.setup();
    yield();
    if (SYSLOGP_INFO){
        SYSLOGP("Setup done");
        SYSLOGP_END;
    }
}

void loop(void) {
    MOS_WDT_RESET();
    panel.loop();
    yield(); 
    network.loop();
    yield();
    webserver.loop();
    yield(); 
    telnet.loop();
    yield();
    mqttclient.loop();
    yield();
    mshell.loop();
    yield();
}
