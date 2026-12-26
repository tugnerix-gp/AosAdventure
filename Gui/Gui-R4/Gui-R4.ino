
#include <WDT.h>
#include <WifiInfoR4.h>
#include <MaikOS_SD.h>
#include <MaikOS_NET.h>
#include "Modules.h"
#include "SdCard.h"

void setup() {
    // WDT ist immer deaktiviert !
    // Disable CS
    digitalWrite(CS_SDCARD, HIGH);
    pinMode(CS_SDCARD, OUTPUT);
#ifdef DEBUG_VERSION
#warning DEBUG Version
#else
#warning RELEASE Version
    LOGP_LN("WDT enable");
    WDT.begin(5592); // max value = 5592: zu kurz! Programm resetiert! TODO
#endif

#if 0 // nicht notwendig, MCUFRIEND_kbv resetiert das TFT Display
      // 2. Harter, langer Reset-Puls auf A4(LCD_RST) für TFT Display
    digitalWrite(LCD_RST, HIGH);
    pinMode(LCD_RST, OUTPUT);
    delay(20);
    digitalWrite(LCD_RST, LOW);
    delay(200);   // Deutlich länger als die 1-2ms der MCUFRIEND_kbv Library
    digitalWrite(LCD_RST, HIGH);
    delay(200);  // Warte
#endif
    
    maik.setup(&error);
    MOS_WDT_RESET();
    maik_sd.setup(&sdcard, &syslog);
    maik_net.setup(&network, &mqttclient);
    panel.setup();

    // Open serial communications and wait for port to open:
    Serial.begin(DEBUG_BAUD_RATE);
#ifdef DEBUG_VERSION
    unsigned long start = millis();
    while (!Serial && (millis() - start < 2000)) {
        ; // wait for serial port to connect. Needed for native USB port only
    }
#endif
    MOS_WDT_RESET();

    LOGP("\n\n---START---\n");

    //randomSeed(815);
    sdcard.setup();
    MOS_WDT_RESET();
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
    MOS_WDT_RESET();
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
    MOS_WDT_RESET();
    telnet.loop();
    ntpclient.loop();
    mqttclient.loop();
    MOS_WDT_RESET();
    mshell.loop();
    MOS_WDT_RESET();
    mgui.loop();
}
