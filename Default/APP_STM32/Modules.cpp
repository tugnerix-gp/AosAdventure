/*
 * Moduls.cpp
 *
 *  Created on: 28.10.2022
 *      Author: maik
 */


#include "Modules.h"

Error error;
ControlPanel panel;
Settings settings;
NtpClient ntpclient;
SDCard sdcard;
Network network;
Telnetserver telnet;
Syslog syslog;
A_RTC mosrtc;
#if !defined BLUEPILL
Webserver webserver;
MqttClient mqttclient;
#endif
