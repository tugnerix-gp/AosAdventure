#ifndef MAIKAP_KERMIT_H_
#define MAIKAP_KERMIT_H_

#include <DebugPrint.h>

#define TASK_INTERVAL_BAROMETER (1000L * 10)   // alle 10 sec Werte auslesen, alle 10 sec gesendet (HCOM)
#define TASK_INTERVAL_HUMIDITY (1000L * 10)   // alle 10 sec Werte auslesen, alle 10 sec gesendet (HCOM)
#define TASK_INTERVAL_SENSOR (200L)  // 9600 Baud: 1000 Bytes / Sec, 100Bytes/ms * 2 Wege 
#define TASK_INTERVAL_LOGGER (1000L * 60 * 5)   // all 5 min Daten speichern
#define TASK_INTERVAL_DISPLAY (1000L * 60 * 5)   // all 5 min Daten an das Display senden


enum APP_E_NUM {
    E_NUM_APPLICATION = E_NUM_APP,
    E_NUM_HUMIDITY
};



#endif
