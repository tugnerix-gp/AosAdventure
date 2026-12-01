/*
 * Network.h
 *
 *  Created on: 26.10.2023
 *      Author: maik
 */

#ifndef NETWORK_H_
#define NETWORK_H_

#include <EthService.h>


class Network : public ETH_Service
{
private:
    void pinConfig();

public:
    void setup();
};

#endif
