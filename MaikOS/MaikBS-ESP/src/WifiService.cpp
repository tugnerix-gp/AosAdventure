//#define DEBUG

#include <ESP8266mDNS.h>
#include <Flags.h>
#include <BasicNetSettings.h>
#include <IP_Address.h>
#include <SyslogPrint.h>
#include "WifiServiceESP.h"


#define SSID "my_wifi_ssid"
#define PASSWORD "my_wifi_password"


void WIFI_Service::setup()
{
    basic_net.mac.fromString(WiFi.macAddress(), ':');
    if (!Flags::get(basic_net.flags, SERVER_FLAG_DHCP_ON)){    
        WiFi.config(basic_net.ip,
                    basic_net.dns,
                    basic_net.gateway,
                    basic_net.netmask);
    }

    start();
    
    if (Flags::get(basic_net.flags, SERVER_FLAG_MDNS_ON))
    {
        if (MDNS.begin(hostname)) {
            mdns_started = true;
            if (SYSLOGP_INFO){
                SYSLOGP("MDNS responder ON");
                SYSLOGP_END;
            }
        }
    } else {
        if (SYSLOGP_INFO){
            SYSLOGP("MDNS responder OFF");
            SYSLOGP_END;
        }
    }
}


void WIFI_Service::start()
{
    WiFi.forceSleepWake();
    WiFi.mode(WIFI_STA);
    wifi_station_connect();
    //WiFi.begin(SSID, PASSWORD);
    WiFi.begin(wifi_net.ssid, wifi_net.password);
    wifi_on = true;
    if (SYSLOGP_INFO){
        SYSLOGP("WiFi connect ...");
        SYSLOGP_END;
    }
}

void WIFI_Service::stop()
{
    WiFi.disconnect();
    WiFi.mode(WIFI_OFF);
    WiFi.forceSleepBegin();
    delay(1);
    wifi_on = false;
}

void WIFI_Service::timed_off()
{
    time_t now;
    tm tm;
    time(&now);
    localtime_r(&now, &tm);
    if (tm.tm_hour == wifi_net.hour_off &&
        tm.tm_min == wifi_net.minute_off){
        stop();
    }
}

void WIFI_Service::timed_on()
{
    time_t now;
    tm tm;
    time(&now);
    localtime_r(&now, &tm);
    if (tm.tm_hour == wifi_net.hour_on &&
        tm.tm_min == wifi_net.minute_on){
        start();
    }
}

void WIFI_Service::connect()
{
    // Wait for connection
    if (WiFi.status() != WL_CONNECTED) {
        if (link == true){
            link = false;
            if (SYSLOGP_INFO){
                SYSLOGP("WiFi link OFF");
                SYSLOGP_END;
            }
        }
        LOGP(".");
    } else {
        if (link == false){
            link = true;
            IPAddress ip = WiFi.localIP(); 
            if (SYSLOGP_INFO){
                SYSLOGP("WiFi link ON, SSID:");
                SYSLOGP_VAR(wifi_net.ssid);
                SYSLOGP(" IP:");
                SYSLOGP_VAR(ip);
                //SYSLOGP_VAR(IP_Address::toString(ip).c_str());
                SYSLOGP_END;
            }
            if (ip == IPAddress(0,0,0,0)){
                link = false;
                MOS_FATAL(E_NUM_NET);
            }
        }
    }
}



void WIFI_Service::run()
{
    if (Flags::get(wifi_net.flags, WIFI_FLAG_TIMED_OFF_ON))
    {
        if (wifi_on){
            timed_off();
        } else {
            timed_on();
        }
    }
    connect();
}

void WIFI_Service::loop()
{
    Task::loop();
    if (link){
        if (mdns_started){
            MDNS.update();
        }
    }
}
