/*
 * Modules.h
 *
 *  Created on: 28.10.2022
 *      Author: maik
 */

#ifndef MODULES_H_
#define MODULES_H_

#include "Application.h"
#include "Error.h"
#include "ControlPanel.h"
#include "Webserver.h"
#include "Settings.h"
#include "NtpClient.h"
#include "MqttClient.h"
#include "SdCard.h"
#include "Network.h"
#include "Telnetserver.h"
#include "Syslog.h"
#include "RTC.h"
#include "ShellCommands.h"

extern Error error;
extern ControlPanel panel;
//extern Webserver webserver;
extern Settings settings;
extern NtpClient ntpclient;
//extern MqttClient mqttclient;
extern SDCard sdcard;
extern Network network;
extern Telnetserver telnet;
extern Syslog syslog;
extern A_RTC mosrtc;

#endif                          /* MODULS_H_ */
