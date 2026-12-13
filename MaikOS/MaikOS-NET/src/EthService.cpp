//#define DEBUG

#include <EthService.h>

#ifdef USE_ETHERNET

#include <Flags.h>
#include <BasicNetSettings.h>
#include <IP_Address.h>
#include <DebugPrint.h>
#include <SyslogPrint.h>

#define RECONNECT_COUNTER  ( (3 * 60 * 1000L) / TASK_INTERVAL_NET_LINK) // 3 min

void ETH_Service::connect()
{
    if (!Flags::get(basic_net.flags, SERVER_FLAG_DHCP_ON)){    
        Ethernet.begin(basic_net.mac.mac,
                       basic_net.ip,
                       basic_net.dns,
                       basic_net.gateway,
                       basic_net.netmask);
    } else {
        Ethernet.begin(basic_net.mac.mac);
    }

    // Check for Ethernet hardware present
    if (Ethernet.hardwareStatus() == EthernetNoHardware) {
        if (SYSLOGP_ERROR){
            SYSLOGP("ETH shield was not found.");
            SYSLOGP_END;
        }
        init = false;
        return;
    }
    if (SYSLOGP_INFO){
        SYSLOGP("ETH connect");
        SYSLOGP_END;
    }
    init = true;
}

void ETH_Service::check_ip()
{
    IPAddress ip = Ethernet.localIP(); 
    // DHCP or wiznet 5100: wait for IP
    if (ip == IPAddress(0,0,0,0)){
        if (reconnect_counter++ > RECONNECT_COUNTER){
            reconnect_counter = 0;
            if (SYSLOGP_FATAL){
                SYSLOGP("ETH IP:");
                SYSLOGP_VAR(IP_Address::toString(ip).c_str());
                SYSLOGP_END;
            }
            MOS_FATAL(E_NUM_NET);
        }
        return;
    }
    if (SYSLOGP_INFO){
        SYSLOGP("ETH link ON, IP: ");
        SYSLOGP_VAR(IP_Address::toString(ip).c_str());
        SYSLOGP_END;
    }
    basic_net.ip = ip;
    LOGP("Netmask: ");
    ip = Ethernet.subnetMask(); 
    LOGP_VAR_LN(ip);
    basic_net.netmask = ip;
    LOGP("Gateway: ");
    ip = Ethernet.gatewayIP(); 
    LOGP_VAR_LN(ip);
    basic_net.gateway = ip;
    LOGP("DNS: ");
    ip = Ethernet.dnsServerIP(); 
    LOGP_VAR_LN(ip);
    basic_net.dns = ip;
    link = true;
    reconnect_counter = 0;
}

void ETH_Service::check_connection()
{
    auto status = Ethernet.linkStatus();
    switch (status) {
    case Unknown:
        // wiznet 5100
        if (link == false){
            // Set the link status to true as we dont know it 
            LOGP("?");
            check_ip();
        }
        break;
    case LinkON:
        // wiznet 5500
        if (link == false){
            LOGP("!");
            check_ip();
        }
        break;
    case LinkOFF:
        // wiznet 5500
        if (link == true){
            link = false;
            if (SYSLOGP_WARN){
                SYSLOGP("ETH link OFF");
                SYSLOGP_END;
            }
        } else {
            LOGP("|");
        }
        if (reconnect_counter++ > RECONNECT_COUNTER){
            reconnect_counter = 0;
            MOS_FATAL(E_NUM_NET);
        }
        break;
    }
}

void ETH_Service::run()
{
    if (init){
        Ethernet.maintain();
        check_connection();
        if (link){
            // handle dhcp lease
        }
    }
}

#endif
