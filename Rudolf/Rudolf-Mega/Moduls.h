/*
 * Moduls.h
 *
 *  Created on: 28.10.2022
 *      Author: maik
 */

#ifndef MODULS_H_
#define MODULS_H_

#include <MaikAP-Rudolf.h>
#include <ClientsNetSettings.h>
#include <GRB_Strip.h>
#include <PixelStrip.h>
#include <Meter.h>
#include <Matrix.h>
#include "Rudolf.h"
#include "Error.h"
#include "Relay.h"
#include "ControlPanel.h"
#include "Settings.h"
#include "SdCard.h"
#include "Webserver.h"
#include "NtpClient.h"
#include "MqttClient.h"
#include "Mode.h"
#include "Network.h"
#include "Telnetserver.h"
#include "Syslog.h"
#include "RTC.h"

extern Relay relay;
extern Mode mode;
extern Telnetserver telnet;



#ifdef USE_GRB
extern GRB_Strip grb_strip1;
#endif

#ifdef USE_PIXEL
extern PixelStrip pixel_strip1;
extern Meter meter;
#endif

#ifdef USE_MATRIX
extern Matrix matrix;
#endif



void setup_modules();


#endif                          /* MODULS_H_ */
