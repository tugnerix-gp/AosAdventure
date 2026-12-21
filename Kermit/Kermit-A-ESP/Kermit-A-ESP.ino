//#define DEBUG

#include <WifiInfoESP.h>
#include <MaikOS_SD.h>
#include <MaikOS_NET.h>
#include "Modules.h"
#include "ShellCommands.h"

void setup(void) {
    digitalWrite(CS_SDCARD, HIGH); // Disable CS, set HIGH before OUTPUT
    pinMode(CS_SDCARD, OUTPUT);
    Serial.begin(DEBUG_BAUD_RATE);
#ifdef DEBUG_VERSION
#warning DEBUG Version
    Serial.setDebugOutput(true);
#else
#warning RELEASE Version
    Serial.setDebugOutput(false);
#endif
    // Delay wird für Debug und Release benötigt.
    delay(1000); // wait for serial output completly
    yield();
    
    LOGP("\n\n---START---\n");

    maik.setup(&error);
    maik_sd.setup(&sdcard, &syslog);
    maik_net.setup(&network, &mqttclient);
    panel.setup();

    SoftSerial.begin(SOFT_BAUD_RATE,
                     EspSoftwareSerial::SWSERIAL_8N1,
                     SOFT_UART_RX, SOFT_UART_TX,
                     false, 100);

    relay.setup();
    hostcom.setup();
    yield(); 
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
#ifdef DEBUG_PRINT
    wifiinfo.scan_init();
    wifiinfo.scan(Serial);
    yield();
#endif
    ntpclient.setup();
    network.setup();
    webserver.setup();
    yield();
    telnet.setup();
    yield(); 
    mqttclient.setup();
    yield();
    logger.setup();
    if (SYSLOGP_INFO){
        SYSLOGP("Setup done");
        SYSLOGP_END;
    }
}

void loop(void) {
    panel.loop();
    yield(); 
    hostcom.loop();
    yield(); 
    hcom.loop();
    yield(); 
    network.loop();
    ntpclient.handle_log();
    yield();
    webserver.loop();
    yield(); 
    telnet.loop();
    yield();
    mqttclient.loop();
    yield();
    mshell.loop();
    yield();
    logger.loop();
    yield();
    display.loop();
}
