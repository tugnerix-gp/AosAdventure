/*
 * Moduls.h
 *
 *  Created on: 17.10.2022
 *      Author: maik
 */

#ifndef MODULS_H_
#define MODULS_H_

#include <LalineaAppSettings.h>
#include "Lalinea.h"
#include "Error.h"
#include "LF_control.h"
#include "MAN_control.h"
#include "UltraSonic.h"
#include "LineSensor.h"
#include "IR_receiver.h"
#include "ControlPanel.h"
#include "Settings.h"
#include "HostComSlave.h"
#include "Hcom.h"
#include "Encoder.h"
#include "MakeblockSensor.h"
#include "PololuSensor.h"
#include "DC_motor.h"

extern DC_motor dc_motor;
//extern MakeblockSensor makeblock;
extern PololuSensor pololu;
extern MAN_control man;
extern Follower follower;
extern UltraSonic sonic;
extern LineSensor line;
extern InfraredReceiver receiver;
extern ControlPanel panel;
extern Settings settings;
extern AppSettings appset;
extern HostComSlave hostcom;
extern Hcom hcom;
extern Encoder encoder;

#endif /* MODULS_H_ */
