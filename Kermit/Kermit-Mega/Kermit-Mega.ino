//#define DEBUG

#include <avr/wdt.h>
#include <MaikOS_SD.h>
#include <MaikOS_NET.h>
#include "Moduls.h"
#include "ShellCommands.h"


void setup() {
    wdt_disable();           // 16-ms-Notfall-Timer vom Reset stoppen
    // Chip Select Signale müssen ganz am Anfang initialisiert werden!  
    digitalWrite(CS_ETHERNET, HIGH); // Disable CS, HIGH vor OUTPUT
    pinMode(CS_ETHERNET, OUTPUT);
    digitalWrite(CS_SDCARD, HIGH); // Disable CS
    pinMode(CS_SDCARD, OUTPUT);
#ifdef DEBUG_VERSION
#warning DEBUG Version (WDT disabled)
#else
#warning RELEASE Version (WDT enabled: 8s)
    // Bootloader muss bei manchen Boards geflashed werden!
    // Bootloader muss den WDT ausschalten,
    // sonst bleibt der WDT bei einem Reset haengen!
    wdt_enable(WDTO_8S);
#endif
    pinMode(W5500_RST, OUTPUT);
    digitalWrite(W5500_RST, LOW);  // W5500 hart zurücksetzen
    delay(200);
    digitalWrite(W5500_RST, HIGH); // W5500 wieder aktivieren
    delay(200);                    // Warten, bis der W5500-Quarz stabil schwingt
    maik.setup(&error);
    MOS_WDT_RESET();
    maik_sd.setup(&sdcard, &syslog);
    maik_net.setup(&network, &mqttclient);
    panel.setup();
    
    // Open serial communications and wait for port to open:
    Serial.begin(DEBUG_BAUD_RATE);
  
    LOGP("\n\n----START----\n");
    
    //analog Input is floating
    randomSeed(analogRead(ANALOG_RANDOM_SEED));
    Wire.begin();
    Wire.setWireTimeout(3000, true); // Bricht hängende I2C-Transfers nach 3 ms ab und resettet den Bus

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
    relay.setup();
    humidity.setup();
    barometer.setup();
    network.setup();
    webserver.setup();
    MOS_WDT_RESET();
    telnet.setup();
    ntpclient.setup();
    mqttclient.setup();
    logger.setup();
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
    humidity.loop();
    barometer.loop();
    network.loop();
    webserver.loop();
    telnet.loop();
    ntpclient.loop();
    mqttclient.loop();
    display.loop();
    logger.loop();
    mshell.loop();
}
