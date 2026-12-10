//#define DEBUG

#include <Arduino.h>
#include <Flags.h>
#include <ClientsNetSettings.h>
#include <SyslogPrint.h>
#include <time.h>
#include <coredecls.h> // Wichtig für settimeofday_cb()
#include <IP_Address.h>
#include "NtpClientESP.h"

#define MY_TZ "CET-1CEST,M3.5.0/02,M10.5.0/03"


void NTP_time_set()
{
    time_t now = time(nullptr);
    if (SYSLOGP_INFO){
        SYSLOGP("NTP set time: ");
        SYSLOGP_VAR(ctime(&now));
        SYSLOGP_END;
    }
}


void NtpClient::setup()
{
     // Bleibt über die gesamte Laufzeit erhalten:
    static char ntp_ip_str[16];

    // Temporären String sicher in das statische char-Array kopieren:
    strncpy(ntp_ip_str, IP_Address::toString(clients_net.ntp_server_ip).c_str(), sizeof(ntp_ip_str));
    ntp_ip_str[sizeof(ntp_ip_str) - 1] = '\0'; // Null-Terminierung garantieren
 
    if (Flags::get(clients_net.flags, CLIENT_FLAG_NTP_ON)) {
        settimeofday_cb(NTP_time_set);
#ifdef USE_SERVER_URL
        if (Flags::get(clients_net.flags, CLIENT_FLAG_NTP_URL)) {
            configTime(MY_TZ, clients_net.ntp_server_url);
            if (SYSLOGP_INFO){
                SYSLOGP("NTP client ON -> ");
                SYSLOGP_VAR(clients_net.ntp_server_url);
                SYSLOGP_END;
            }
        } else {
#endif
            configTime(MY_TZ, ntp_ip_str);
            if (SYSLOGP_INFO){
                SYSLOGP("NTP client ON -> ");
                SYSLOGP_VAR(ntp_ip_str);
                SYSLOGP_END;
            }
#ifdef USE_SERVER_URL
        }
#endif
    } else {
        if (SYSLOGP_INFO){
            SYSLOGP("NTP client OFF");
            SYSLOGP_END;
        }
    } 
}
