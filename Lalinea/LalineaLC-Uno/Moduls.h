/*
 * Moduls.h
 *
 *  Created on: 17.10.2022
 *      Author: maik
 */

#ifndef MODULS_H_
#define MODULS_H_

#include "MyAppSettings.h"
#include "Application.h"
#include "ControlPanel.h"
#include "Error.h"
#include "Settings.h"
#include "DC_motor.h"
#include "IR_receiver.h"
#include "UltraSonic.h"
#include "LineSensor.h"
#include "LF_control.h"
#include "OsoyooSensor.h"
#include "MAN_control.h"

extern ControlPanel panel;
extern Error error;
extern AppSettings appset;
extern Settings settings;
extern DC_motor dc_motor;
extern InfraredReceiver receiver;
extern UltraSonic sonic;
extern LineSensor line;
extern Follower follower;
extern OsoyooSensor osoyoo;
extern MAN_control man;

#endif /* MODULS_H_ */
