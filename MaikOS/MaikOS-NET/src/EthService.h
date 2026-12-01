/*
 * ETH_Service.h
 *
 *  Created on: 26.10.2023
 *      Author: maik
 */

#ifndef ETH_SERVICE_H_
#define ETH_SERVICE_H_

#include <MOS_Boards.h>

#ifdef USE_ETHERNET

/* Only one library of ethernet, ethernetENC shall be linked with, disable the others */
/* ethernet: WIZNET 5100, 5500, HW Sockets: text size = 30 kB,
   wiz 5100 no linkstatus, wiz 5500 suports link status  */
/* ethernetENC: ENC 28J60 software TCP/IP stack: text = 36 kB, to big for Arduino UNO */
/* ethernet2.h, ethernet3.h are not needed since ethernet.h supports Wiznet 5500 */

#include <Task.h>
#include <Options.h>
#if defined ETH_WIZNET
#include <Ethernet.h>
#elif defined ETH_ENC
#include <EthernetENC.h>
#endif
#include "NetService.h"

class ETH_Service : public NET_Service, public Task
{
private:
    void check_ip();

protected:
    void connect();
    void check_connection();
    void run();
    bool init = false;
    int reconnect_counter = 0;
    
public:
    ETH_Service():Task(TASK_INTERVAL_NET_LINK){};
};

#endif
#endif
