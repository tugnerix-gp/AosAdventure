#ifndef RUDOLF_WIFI_H_
#define RUDOLF_WIFI_H_

#include <DebugPrint.h>
#include <SyslogPrint.h>

#ifndef APP_RUDOLF
#error wrong APP defined
#endif

#include <ESP_12E_Module.h>
#include <MaikAP-Rudolf.h>

#define PIXEL_STRIP_1_PIN    D1
#define MATRIX_PIN_1         D2
#define RELAY_0_PIN          FLASH_BUTTON

#endif
