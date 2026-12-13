//#define DEBUG

#include <Flags.h>
#include <ClientsNetSettings.h>
#include <IP_Address.h>
#include <MaikOS_NET.h>
#include <DebugPrint.h>
#include <SyslogPrint.h>
#include "NtpService.h"

#if !(defined BS_NTP_CLIENT) 

NTP_Service::NTP_Service(UDP& udp)
:
    Task(TASK_INTERVAL_NTP),
    ntp(udp)
{
}

void NTP_Service::setup()
{
    ntp.setTimeOffset(0);
    ntp.setUpdateInterval(TASK_INTERVAL_NTP_UPDATE);
#ifdef USE_SERVER_URL
    if (Flags::get(clients_net.flags, CLIENT_FLAG_NTP_URL)) {
        ntp.setPoolServerName(clients_net.ntp_server_url);
        if (SYSLOGP_INFO){
            SYSLOGP("NTP: ");
            SYSLOGP_VAR(clients_net.ntp_server_url);
            SYSLOGP_END;
        }
    } else {
#endif
        ntp.setPoolServerIP(clients_net.ntp_server_ip);
        if (SYSLOGP_INFO){
            SYSLOGP("NTP: ");
            SYSLOGP_VAR(IP_Address::toString(clients_net.ntp_server_ip).c_str());
            SYSLOGP_END;
        }
#ifdef USE_SERVER_URL
    }
#endif
}

/* NTP kann nur eingeschaltet werden.
   Um zu stopen muss das NTP Flag ausgeschaltet und
   ein Reset durchgefuehrt werden. */

void NTP_Service::start()
{
    if (Flags::get(clients_net.flags, CLIENT_FLAG_NTP_ON)) {
        if (SYSLOGP_INFO){
            SYSLOGP("NTP: ON");
            SYSLOGP_END;
        }
        ntp.begin();
        running = true;
    } else {
        if (SYSLOGP_INFO){
            SYSLOGP("NTP: OFF");
            SYSLOGP_END;
        }
    }
}

void NTP_Service::run()
{
    if (maik_net.net_service->link){
        if (!running){
            start();
        }
        if (running){
            bool updated;
            MOS_WDT_RESET();
            if (is_time_set){
                updated = ntp.update();
            } else {
                updated = ntp.forceUpdate();
            }
            MOS_WDT_RESET();
            if (updated){
                unsigned long epoch = ntp.getEpochTime(); // UNIX time UTC
                set_time(epoch, is_time_set);
                is_time_set = true;
            }
        }
    } else {
        if (running){
            running = false;
        }
    }
}

#endif
