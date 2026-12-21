//#define DEBUG

#include <avr/wdt.h>
#include <MaikAP-Rudolf.h>
#include <MaikOS_SD.h>
#include <MaikOS_NET.h>
#include "Moduls.h"
#include "ShellCommands.h"
#include "Controller.h"

/* Bei einem Reset durch WDT wird das Ethernet Shild (W5100) nicht resetiert.
 * Dies kann zu Fehlern und Hängenbleiben führen.
 * Eine Resetierung des Ethernet Shields findet nur bei einem Power ON statt.
 */

void setup() {
    wdt_disable();           // 16-ms-Notfall-Timer vom Reset stoppen
    // Chip Select Signale müssen ganz am Anfang initialisiert werden! (Disable CS)  
    digitalWrite(CS_ETHERNET, HIGH); // Setze HIGH vor OUTPUT um low Glitches zu vermeiden
    pinMode(CS_ETHERNET, OUTPUT); 
    digitalWrite(CS_SDCARD, HIGH); // Setze HIGH vor OUTPUT um low Glitches zu vermeiden
    pinMode(CS_SDCARD, OUTPUT);  
#ifdef DEBUG_VERSION
#warning DEBUG Version (WDT disabled)
#else
#warning RELEASE Version (WDT enabled 8s)
    // Bootloader muss bei manchen Boards geflashed werden!
    // Bootloader muss den WDT ausschalten,
    // sonst bleibt der WDT bei einem Reset haengen!
    wdt_enable(WDTO_8S);
#endif
    delay(2000); // wait for W5100 shield eth chip reset signal, done with RC-Glied
    maik.setup(&error);
    MOS_WDT_RESET();
    maik_sd.setup(&sdcard, &syslog);
    maik_net.setup(&network, &mqttclient);
    panel.setup();

    // Open serial communications and wait for port to open:
    Serial.begin(DEBUG_BAUD_RATE);
    
    LOGP("\n\n---START---\n");
    
    // analog Input is floating
    randomSeed(analogRead(ANALOG_RAND_SEED));

    sdcard.setup();
    MOS_WDT_RESET();
    mosrtc.setup();
    syslog.setup();
    if (SYSLOGP_INFO){
        SYSLOGP(APP_INFO_STR);
        SYSLOGP_END;
    }
    settings.setup();
    syslog.set_level(rudolf.app.syslog_level);
    commands.setup();
    mode.setup();
    relay.setup();
    setup_modules();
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
    telnet.loop();
    ntpclient.loop();
    mqttclient.loop();
#ifdef USE_GRB
    grb_strip1.loop();
#endif
#ifdef USE_PIXEL     
    pixel_strip1.loop();
#endif
#ifdef USE_MATRIX
    matrix.loop();
#endif
    mshell.loop();
    controller.loop();
}
