//#define DEBUG

#include <WifiInfoESP.h>
#include <MaikOS_SD.h>
#include <MaikOS_NET.h>
#include "Modules.h"
#include "ShellCommands.h"
#include "Controller.h"

void setup(void) {
    digitalWrite(CS_SDCARD, HIGH); // setze HIGH vor OUTPUT um Glitches zu vermeiden
    pinMode(CS_SDCARD, OUTPUT);
    Serial.begin(DEBUG_BAUD_RATE);
#ifdef DEBUG_VERSION
#warning DEBUG Version
    Serial.setDebugOutput(true);
#else
#warning RELEASE Version
    Serial.setDebugOutput(false);
#endif
    delay(1000); // wait for serial output completly, sollte in release und debug aufgerufen werden 

    LOGP("\n\n---START---\n");

    maik.setup(&error);
    maik_sd.setup(&sdcard, &syslog);
    maik_net.setup(&network, &mqttclient);
    panel.setup();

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
    syslog.set_level(rudolf.app.syslog_level);
    commands.setup();
    yield(); 
    mode.setup();
    yield();
    relay.setup();
    yield();
    setup_modules();
    yield();
#ifdef DEBUG_PRINT
    wifiinfo.scan_init();
    wifiinfo.scan(Serial);
    yield();
#endif    
    ntpclient.setup();
    network.setup();
    yield();
    webserv.setup();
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
    panel.loop();
    yield(); 
    network.loop();
    ntpclient.handle_log();
    yield();
    webserv.loop();
    yield(); 
    telnet.loop();
    yield();
    mqttclient.loop();
    yield();
#ifdef USE_PIXEL     
    pixel_strip1.loop();
    yield();
#endif
#ifdef USE_MATRIX
    matrix.loop();
    yield();
#endif
    mshell.loop();
    yield();
    controller.loop();
}
