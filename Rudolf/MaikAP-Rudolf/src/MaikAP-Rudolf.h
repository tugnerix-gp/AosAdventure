#ifndef MAIKAP_RUDOLF_H_
#define MAIKAP_RUDOLF_H_

#include <Arduino.h>
#include <DebugPrint.h>
#include "RudolfAppSettings.h"

#define ADAFRUIT   // uncomment if you want use Adafruit Neopixel for Strip and Matrix
//#define FASTLED  // uncomment if you want use FastLED (Neopixel) for Trip and Matrix

#define USE_GRB
#define USE_PIXEL
#define USE_MATRIX

#define TASK_INTERVAL_GRB (200L)
#define TASK_INTERVAL_PIXEL (200L)
#define TASK_INTERVAL_MATRIX (100L)


enum APP_E_NUM {
    E_NUM_APP_1 = E_NUM_APP
};


enum RUDOLF_MASK {
    RUDOLF_MASK_GREEN = 1 << 0,
    RUDOLF_MASK_RED = 1 << 1,
    RUDOLF_MASK_BLUE = 1 << 2
};

enum COLOR_MASK {
    COLOR_MASK_GREEN,
    COLOR_MASK_RED,
    COLOR_MASK_BLUE
};

#define RUDOLF_COLOR_SIZE 256
#define RUDOLF_COLOR_MAX (RUDOLF_COLOR_SIZE - 1)

class Rudolf
{
private:
public:
    AppSettings app;

};

extern Rudolf rudolf;


#endif
