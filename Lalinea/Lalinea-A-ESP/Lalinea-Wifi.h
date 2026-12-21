#ifndef LALINEA_WIFI_H_
#define LALINEA_WIFI_H_

#include <DebugPrint.h>
#include <SyslogPrint.h>

#ifndef APP_LALINEA
#error wrong APP defined
#endif

#include <ESP_12E_Module.h>

enum APP_E_NUM {
    E_NUM_APPLICATION = E_NUM_APP
};


#define TASK_INTERVAL_HCOM_HOST 200L

#endif // LALINEA_WIFI_H_
