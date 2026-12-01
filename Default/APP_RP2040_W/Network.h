/*
 * Network.h
 *
 *  Created on: 26.10.2023
 *      Author: maik
 */

#ifndef NETWORK_H_
#define NETWORK_H_

#include <WifiServiceRP2040.h>


class Network : public WIFI_Service
{
private:
public:
    void setup();
};

#endif
