//#define DEBUG

#include <WifiInfoESP.h>
#include <MaikOS_SD.h>
#include <MaikOS_NET.h>
#include "Modules.h"
#include "ShellCommands.h"

void setup(void) {
    char stack;
    delay(1000);    
    maik_sd.setup(&sdcard, &syslog);
    maik_net.setup(&network, &mqttclient);
    maik.setup(&error);
    panel.setup();
    panel.stackStart(&stack);
    Serial.setDebugOutput(false);
    delay(1000);    
    Serial.begin(DEBUG_BAUD_RATE);
    LOGP_LN("\n------------RESET--------------\n");

#ifdef DEBUG_VERSION
#warning DEBUG Version
#else
#warning RELEASE Version
#endif

    SoftSerial.begin(SOFT_BAUD_RATE,
                     EspSoftwareSerial::SWSERIAL_8N1,
                     SOFT_UART_RX, SOFT_UART_TX,
                     false, 300);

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
    syslog.set_level(appset.syslog_level);
    commands.setup();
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
    network.loop();
    yield(); 
    webserv.loop();
    yield(); 
    telnet.loop();
    yield();
    mqttclient.loop();
    yield();
    mshell.loop();
    yield();
}
