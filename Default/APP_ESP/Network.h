/*
 * Network.h
 *
 *  Created on: 26.10.2023
 *      Author: maik
 */

#ifndef NETWORK_H_
#define NETWORK_H_

#include <WifiServiceESP.h>


class Network : public WIFI_Service
{
private:
public:
    void setup();
};


extern Network network;

#endif
