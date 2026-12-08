#ifndef MODULES_H_
#define MODULES_H_

#include <SoftwareSerial.h>
#include <ClientsNetSettings.h>
#include <NtpClientESP.h>
#include <Telnetserver.h>

#include "Kermit-Wifi.h"
#include "Error.h"
#include "ControlPanel.h"
#include "Settings.h"
#include "Webserver.h"
#include "MqttClient.h"
#include "SdCard.h"
#include "Hcom.h"
#include "HostComMaster.h"
#include "Relay.h"
#include "Logger.h"
#include "Display.h"
#include "Network.h"
#include "Syslog.h"

extern EspSoftwareSerial::UART SoftSerial;

extern Hcom hcom;
extern HostComMaster hostcom;
extern Relay relay;
extern Logger logger;
extern Display display;
extern Telnetserver telnet;
extern NtpClient ntpclient;

#endif
