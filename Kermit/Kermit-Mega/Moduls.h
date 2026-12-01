/*
 * Moduls.h
 *
 *  Created on: 28.10.2022
 *      Author: maik
 */

#ifndef MODULS_H_
#define MODULS_H_

#include <ClientsNetSettings.h>
#include "Kermit.h"
#include "Error.h"
#include "Relay.h"
#include "ControlPanel.h"
#include "Humidity.h"
#include "Barometer.h"
#include "Webserver.h"
#include "Settings.h"
#include "NtpClient.h"
#include "MqttClient.h"
#include "SdCard.h"
#include "Display.h"
#include "Logger.h"
#include "Network.h"
#include "Telnetserver.h"
#include "Syslog.h"
#include "RTC.h"

extern Relay relay;
extern Humidity humidity;
extern Barometer barometer;
extern Display display;
extern Logger logger;
extern Telnetserver telnet;

#endif                          /* MODULS_H_ */
