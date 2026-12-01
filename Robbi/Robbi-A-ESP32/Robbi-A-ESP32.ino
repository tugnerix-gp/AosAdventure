//#define DEBUG

#include <WifiInfoESP32.h>
#include <MaikOS_SD.h>
#include <MaikOS_NET.h>
#include "Modules.h"

void setup(void) {
    char stack;
    delay(3000); // wait for serial output completly
    maik.setup(&error);
    maik_sd.setup(&sdcard, &syslog);
    maik_net.setup(&network, &mqttclient);
    panel.setup();
    panel.stackStart(&stack);
    Serial.begin(DEBUG_BAUD_RATE);
    Serial.setDebugOutput(false);
    LOGP_LN("\n------------RESET---------------\n");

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
