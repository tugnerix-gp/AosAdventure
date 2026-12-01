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
#include "Error.h"
#include "ControlPanel.h"
#include "Webserver.h"
#include "Settings.h"
#include "NtpClient.h"
#include "MqttClient.h"
#include "SdCard.h"
#include "ShellCommands.h"
#include "Network.h"
#include "Telnetserver.h"
#include "Syslog.h"
#include "RTC.h"
#include "Screen_home.h"
#include "Screen_menu.h"
#include "Screen_settings.h"
#include "Screen_system.h"

extern Error error;
extern ControlPanel panel;
extern Webserver webserver;
extern Settings settings;
extern NtpClient ntpclient;
extern MqttClient mqttclient;
extern SDCard sdcard;
extern Network network;
extern Telnetserver telnet;
extern Syslog syslog;
extern A_RTC mosrtc;

extern MGui mgui;
extern ScreenHome screen_home;
extern ScreenMenu screen_menu;
extern ScreenSettings screen_settings;
extern ScreenSystem screen_system;

#endif                          /* MODULS_H_ */
