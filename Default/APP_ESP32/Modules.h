#ifndef MODULES_H_
#define MODULES_H_

#include "Application.h"
#include "Error.h"
#include "ControlPanel.h"
#include "SdCard.h"
#include "Settings.h"
#include "ShellCommands.h"
#include "Webserver.h"
#include "NtpClientESP32.h"
#include "MqttClient.h"
#include "M_Network.h"
#include "Telnetserver.h"
#include "Syslog.h"


extern Error error;
extern ControlPanel panel;
extern Settings settings;
extern NtpClient ntpclient;
extern MqttClient mqttclient;
extern SDCard sdcard;
extern M_Network network;
extern Telnetserver telnet;
extern Syslog syslog;


#endif
