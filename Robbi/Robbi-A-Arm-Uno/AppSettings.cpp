/*
 *  AppSettings.cpp
 *
 *  Created on: 20.10.2022
 *      Author: maik
 */

//#define DEBUG

#include <DebugPrint.h>
#include "AppSettings.h"

void AppSettings::write(struct app_settings *buf)
{
    buf->dummy = dummy;
}

void AppSettings::read(struct app_settings *buf)
{
    dummy = buf->dummy;
}

void AppSettings::print(Print *print)
{
    print->PRINT("DUMMY: ");
    print->PRINT_VAR_LN(dummy);
}

void AppSettings::set_default()
{
    dummy = 42;
}
