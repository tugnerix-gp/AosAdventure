//#define DEBUG

#include <Arduino.h>
#include <Flags.h>
#include <ClientsNetSettings.h>
#include <SyslogPrint.h>
#include "NtpClientESP32.h"

#define MY_NTP_SERVER "at.pool.ntp.org"
#define MY_TZ "CET-1CEST,M3.5.0/02,M10.5.0/03"

void NtpClient::setup()
{
    if (Flags::get(clients_net.flags, CLIENT_FLAG_NTP_ON)) {
#ifdef USE_SERVER_URL
        if (Flags::get(clients_net.flags, CLIENT_FLAG_NTP_URL)) {
            configTime(0, 0, clients_net.ntp_server_url);
            if (SYSLOGP_INFO){
                SYSLOGP("NTP ON: ");
                SYSLOGP_VAR(clients_net.ntp_server_url);
                SYSLOGP_END;
            }
        } else {
            configTime(0, 0, MY_NTP_SERVER);
            if (SYSLOGP_INFO){
                SYSLOGP("NTP ON: ");
                SYSLOGP_VAR(MY_NTP_SERVER);
                SYSLOGP_END;
            }
        }
        setenv("TZ", MY_TZ, 1);
        tzset();
#else
#error USE_SERVER_URL must be defined!
#endif
    } else {
        if (SYSLOGP_INFO){
            SYSLOGP("NTP OFF");
            SYSLOGP_END;
        }
    } 
}

