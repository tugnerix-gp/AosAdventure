//#define DEBUG

#include <Arduino.h>
#include <Flags.h>
#include <ClientsNetSettings.h>
#include <IP_Address.h>
#include <SyslogPrint.h>
#include "WifiServiceRP2040.h"
#include "NtpClientRP2040.h"

#define MY_NTP_SERVER "at.pool.ntp.org"
#define MY_TZ "CET-1CEST,M3.5.0/02,M10.5.0/03"


void NtpClient::setup()
{
    if (Flags::get(clients_net.flags, CLIENT_FLAG_NTP_ON)) {
#ifdef USE_SERVER_URL
        if (Flags::get(clients_net.flags, CLIENT_FLAG_NTP_URL)) {
            NTP.begin(clients_net.ntp_server_url);
            if (SYSLOGP_INFO){
                SYSLOGP("NTP ON: ");
                SYSLOGP_VAR(clients_net.ntp_server_url);
                SYSLOGP_END;
            }
        } else {
#endif
            NTP.begin(clients_net.ntp_server_ip);
            if (SYSLOGP_INFO){
                SYSLOGP("NTP ON: ");
                SYSLOGP_VAR(IP_Address::toString(clients_net.ntp_server_ip).c_str());
                SYSLOGP_END;
            }
#ifdef USE_SERVER_URL
        }
        setenv("TZ", MY_TZ, 1);
        tzset();
#endif
    } else {
        if (SYSLOGP_INFO){
            SYSLOGP("NTP OFF");
            SYSLOGP_END;
        }
    } 
}
