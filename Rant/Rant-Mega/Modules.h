/*
 * Modules.h
 *
 *  Created on: 28.10.2022
 *      Author: maik
 */

#ifndef MODULES_H_
#define MODULES_H_


#include <MGui.h>
#include "Application.h"
#include "Telnetserver.h"
#include "Screen_home.h"
#include "Screen_menu.h"
#include "Screen_game.h"
#include "Screen_sensor.h"
#include "Screen_settings.h"
#include "Screen_system.h"

extern Telnetserver telnet;
extern MGui mgui;
extern ScreenHome screen_home;
extern ScreenMenu screen_menu;
extern ScreenGame screen_game;
extern ScreenSensor screen_sensor;
extern ScreenSettings screen_settings;
extern ScreenSystem screen_system;

#endif                          /* MODULS_H_ */
