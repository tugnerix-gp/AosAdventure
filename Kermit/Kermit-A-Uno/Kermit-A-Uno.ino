//#define DEBUG

#include <Wire.h>
#include <avr/wdt.h>
#include <MaikOS.h>
#include "Kermit-Sensor.h"
#include "Moduls.h"
#include "ShellCommands.h"


void setup() {
    wdt_disable();           // 16-ms-Notfall-Timer vom Reset stoppen
#ifdef DEBUG_VERSION
#warning DEBUG Version (WDT disabled)
#else
#warning RELEASE Version (WDT enabled: 8s)
    // Bootloader muss bei manchen Boards geflashed werden!
    // Bootloader muss den WDT ausschalten,
    // sonst bleibt der WDT bei einem Reset haengen!
    wdt_enable(WDTO_8S);
#endif
  
    maik.setup(&error);
    panel.setup();

    // Open serial communications and wait for port to open:
    Serial.begin(DEBUG_BAUD_RATE);

    LOGP_LN("\n-------RESET-----------\n");
    LOGP_LN(APP_INFO_STR);
    
    Wire.begin();
    Wire.setWireTimeout(3000, true); // Bricht hängende I2C-Transfers nach 3 ms ab und resettet den Bus

    // analog Input is floating
    randomSeed(815);

    SoftSerial.begin(SOFT_BAUD_RATE);
    
    hostcom.setup();
    relay.setup();
    humidity.setup();
    barometer.setup();
    panel.error_off();
    commands.setup();

    LOGP_LN("Setup done!");
}

void loop() {
    MOS_WDT_RESET();
    panel.loop();
    humidity.loop();
    barometer.loop();
    hostcom.loop();
    mshell.loop();
}
