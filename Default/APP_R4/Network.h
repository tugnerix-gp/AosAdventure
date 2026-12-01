/*
 * Network.h
 *
 *  Created on: 26.10.2023
 *      Author: maik
 */

#ifndef NETWORK_H_
#define NETWORK_H_

#include <Arduino.h>
#include "WiFiS3.h"

#include <WifiServiceR4.h>


class Network : public WIFI_Service
{
private:
    bool check_on_time();
    bool check_off_time();

public:
    void setup();
};

#endif
