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
#include "Settings.h"
#include "NtpClient.h"
#include "SdCard.h"
#include "ShellCommands.h"
#include "Network.h"
#include "Telnetserver.h"
#include "Syslog.h"
#include "RTC.h"
#include "Webserver.h"
#include "MqttClient.h"

extern Error error;
extern ControlPanel panel;
extern Settings settings;
extern NtpClient ntpclient;
extern SDCard sdcard;
extern Network network;
extern Telnetserver telnet;
extern Syslog syslog;
extern A_RTC mosrtc;
#if !defined BLUEPILL
extern Webserver webserver;
extern MqttClient mqttclient;
#endif
#endif                          /* MODULS_H_ */
