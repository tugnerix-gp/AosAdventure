/*
 * Modules.h
 *
 *  Created on: 28.10.2022
 *      Author: maik
 */

#ifndef MODULES_H_
#define MODULES_H_

#include <ClientsNetSettings.h>
#include "Grove.h"
#include "Error.h"
#include "Syslog.h"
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
#include "ColorSensor.h"
#include "Accelerometer.h"
#include "RTC.h"
#include "RC_servo.h"
#include "MOS_Stepper.h"
#include "DC_Motor.h"
#include "Telnetserver.h"


extern Relay relay;
extern Humidity humidity;
extern Barometer barometer;
extern Display display;
extern Logger logger;
extern ColorSensor colorsensor;
extern Accelerometer accelerometer;
extern RCservo rc_servo;
extern MOS_Stepper mos_stepper;
extern DC_Motor dc_motor;
extern Telnetserver telnet;

#endif                          /* MODULS_H_ */
