#ifndef MODULES_H_
#define MODULES_H_

#include <SoftwareSerial.h>
#include <LalineaAppSettings.h>
#include <ClientsNetSettings.h>
#include <NtpClientESP.h>
#include <Telnetserver.h>

#include "Lalinea-Wifi.h"
#include "Error.h"
#include "ControlPanel.h"
#include "Settings.h"
#include "Webserver.h"
#include "MqttClient.h"
#include "SdCard.h"
#include "Hcom.h"
#include "HostCom.h"
#include "Network.h"
#include "Syslog.h"


extern EspSoftwareSerial::UART SoftSerial;

extern Hcom hcom;
extern HostCom hostcom;
extern AppSettings appset;
extern Telnetserver telnet;
extern NtpClient ntpclient;


#endif
