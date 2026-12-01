#ifndef MODULES_H_
#define MODULES_H_

#include <MaikOS.h>
#include <MaikAP-Rudolf.h>
#include <ClientsNetSettings.h>
#include <NtpClientESP.h>
#include <Telnetserver.h>
#include <PixelStrip.h>
#include <Meter.h>
#include <Matrix.h>
#include "Rudolf-Wifi.h"
#include "Error.h"
#include "ControlPanel.h"
#include "SdCard.h"
#include "Settings.h"
#include "Relay.h"
#include "Webserver.h"
#include "MqttClient.h"
#include "Mode.h"
#include "Network.h"
#include "Syslog.h"


extern Relay relay;
extern Mode mode;
extern Telnetserver telnet;
extern NtpClient ntpclient;


#ifdef USE_PIXEL
extern PixelStrip pixel_strip1;
extern Meter meter;
#endif


#ifdef USE_MATRIX
extern Matrix matrix;
#endif


void setup_modules();

#endif
