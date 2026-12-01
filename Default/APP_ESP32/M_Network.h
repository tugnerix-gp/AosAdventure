/*
 * Network.h
 *
 *  Created on: 26.10.2023
 *      Author: maik
 */

#ifndef M_NETWORK_H_
#define M_NETWORK_H_

#include <WifiServiceESP32.h>


class M_Network : public WIFI_Service
{
private:
public:
    void setup();
};

#endif
