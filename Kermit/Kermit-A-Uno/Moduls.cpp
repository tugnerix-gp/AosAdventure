/*
 * Moduls.cpp
 *
 *  Created on: 28.10.2022
 *      Author: maik
 */


#include "Moduls.h"

SoftwareSerial SoftSerial(SOFT_UART_RX, SOFT_UART_TX);

Relay relay;
Humidity humidity;
Barometer barometer;
Hcom hcom;
HostComSlave hostcom(&SoftSerial, &hcom);
