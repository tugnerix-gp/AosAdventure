#ifndef MODULES_H_
#define MODULES_H_

//#include <NtpClientRP2040.h>
#include "Application.h"
#include "Error.h"
#include "ControlPanel.h"
#include "SdCard.h"
#include "Settings.h"
#include "ShellCommands.h"
#include "Webserver.h"
#include "MqttClient.h"
#include "Network.h"
#include "Telnetserver.h"
#include "Syslog.h"

extern Error error;
extern ControlPanel panel;
extern Settings settings;
//extern NtpClient ntpclient;
extern MqttClient mqttclient;
extern SDCard sdcard;
extern Network network;
extern Telnetserver telnet;
extern Syslog syslog;
extern Webserver webserver;

#endif
