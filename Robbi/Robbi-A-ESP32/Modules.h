#ifndef MODULES_H_
#define MODULES_H_

#include <SoftwareSerial.h>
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
#include "Hcom.h"
#include "HostCom.h"

extern EspSoftwareSerial::UART SoftSerial;

extern Hcom hcom;
extern HostCom hostcom;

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
