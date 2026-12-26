/* I recommend only to use the 240x320 TFTLCD!
 * Ressources on the UNO are very limited.
 * Use only one Screen to show some Values.
 * Set in MGui.h (MaikOS-GUI Library) the Adafruit TFTLCD Display driver.
 * It uses around 2KB less Flash than the MCUFRIEND_kbv Display driver!
 */


//#define DEBUG

#include <avr/wdt.h>
#include <MaikOS.h>
#include "Error.h"

#include "Modules.h"

void setup(void) {
    wdt_disable();
#ifdef DEBUG_VERSION
#warning DEBUG Version
#else
#warning RELEASE Version
    // Bootloader muss bei manchen Boards geflashed werden!
    // Bootloader muss den WDT ausschalten,
    // sonst belibt der WDT bei einem Reset haengen!
    wdt_enable(WDTO_8S);
#endif
    delay(100); // wait for stabilize signals
    maik.setup(&error);

    // Open serial communications and wait for port to open:
    Serial.begin(DEBUG_BAUD_RATE);

    LOGP("\n\n---START---\n");
    LOGP_LN(APP_INFO_STR);
    
    mgui.setup();
    mgui.set_screen(&screen_home);

    DEBUGP_LN("Setup done!");
}

void loop(void) {
    MOS_WDT_RESET();
    mgui.loop();
}
