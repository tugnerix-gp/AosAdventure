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
#include "ShellCommands.h"
#include "Settings.h"
#include "Network.h"
#include "Webserver.h"
#include "Telnetserver.h"
#include "Syslog.h"
#include "NtpClient.h"
#include "A_RTC.h"
#include "MqttClient.h"
#include "Screen_home.h"
#include "Screen_menu.h"
#include "Screen_settings.h"
#include "Screen_system.h"

extern Error error;
extern ControlPanel panel;
extern Settings settings;
extern Network network;
extern Webserver webserver;
extern Telnetserver telnet;
extern Syslog syslog;
extern NtpClient ntpclient;
extern A_RTC mosrtc;
extern MqttClient mqttclient;
extern MGui mgui;
extern ScreenHome screen_home;
extern ScreenMenu screen_menu;
extern ScreenSettings screen_settings;
extern ScreenSystem screen_system;

#endif                          /* MODULES_H_ */
