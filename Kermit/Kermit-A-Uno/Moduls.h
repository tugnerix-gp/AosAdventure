/*
 * Moduls.h
 *
 *  Created on: 28.10.2022
 *      Author: maik
 */

#ifndef MODULS_H_
#define MODULS_H_

#include <SoftwareSerial.h>

#include "Kermit-Sensor.h"
#include "Relay.h"
#include "Humidity.h"
#include "Barometer.h"
#include "HostComSlave.h"
#include "Hcom.h"
#include "Error.h"
#include "ControlPanel.h"

extern SoftwareSerial SoftSerial;

extern Relay relay;
extern Humidity humidity;
extern Barometer barometer;
extern HostComSlave hostcom;
extern Hcom hcom;

#endif                          /* MODULS_H_ */
