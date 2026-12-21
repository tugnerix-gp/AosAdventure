//#define DEBUG

#include <avr/wdt.h>
#include <MaikOS_NET.h>
#include "Grove.h"
#include "Modules.h"
#include "ShellCommands.h"

/* Bei einem Reset durch WDT wird das Ethernet Shild (W5100) nicht resetiert.
 * Dies kann zu Fehlern und Hängenbleiben führen.
 * Eine Resetierung des Ethernet Shields findet nur bei einem Power ON statt.
 */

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
    
    LOGP("\n\n----START----\n");

    Wire.begin();
    Wire.setWireTimeout(3000, true); // Bricht hängende I2C-Transfers nach 3 ms ab und resettet den Bus

    // analog Input is floating
    randomSeed(analogRead(ANALOG_RANDOM_SEED));
    colorsensor.setup();
  
    sdcard.setup();
    MOS_WDT_RESET();
    mosrtc.setup(); // has to be called before syslog.setup() 
    syslog.setup();
    if (SYSLOGP_INFO){
        SYSLOGP(APP_INFO_STR);
        SYSLOGP_END;
    }
    settings.setup();
    syslog.set_level(settings.app.syslog_level);
    commands.setup();
    relay.setup();
    accelerometer.setup();
    humidity.setup();
    barometer.setup();
    rc_servo.setup();
    mos_stepper.setup();
    dc_motor.setup();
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
    mos_stepper.loop();
    accelerometer.loop();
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
