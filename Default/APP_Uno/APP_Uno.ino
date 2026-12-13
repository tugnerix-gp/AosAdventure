
#include <avr/wdt.h>
#include <Arduino.h>
#include "Application.h"
#include "Error.h"
#include "ControlPanel.h"
#include "ShellCommands.h"
#include "Settings.h"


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

    LOGP_LN("\n------------------------\n");
    LOGP_LN(APP_INFO_STR);

    settings.setup();
    commands.setup();
    LOGP_LN("Setup done!");
}

void loop() {
    MOS_WDT_RESET();
    panel.loop();
    mshell.loop();
}
