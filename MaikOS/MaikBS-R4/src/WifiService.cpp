//#define DEBUG

#include <MOS_Boards.h>

#ifdef USE_WIFI

#include <Arduino.h>
#include <Flags.h>
#include <BasicNetSettings.h>
#include <IP_Address.h>
#include <SyslogPrint.h>
#include "WifiServiceR4.h"


#define MY_SSID "my_wifi_ssid"
#define MY_PASSWORD "my_wifi_password"


void WIFI_Service::printWifiStatus()
{
    // print your board's IP address:
    IPAddress ip = WiFi.localIP();

    if (SYSLOGP_INFO){
        SYSLOGP("WiFi link ON SSID:");
        SYSLOGP_VAR(WiFi.SSID());
        SYSLOGP(" IP:");
        SYSLOGP_VAR(ip); //SYSLOGP_VAR(IP_Address::toString(ip).c_str());
        SYSLOGP_END;
    }

    // print the received signal strength:
    long rssi = WiFi.RSSI();
    LOGP("signal strength (RSSI):");
    LOGP_VAR(rssi);
    LOGP_LN(" dBm");
    if (ip == IPAddress(0,0,0,0)){
        link = false;
        MOS_FATAL(E_NUM_NET);
    }
}

void WIFI_Service::setup()
{
    // check for the WiFi module:
    if (WiFi.status() == WL_NO_MODULE) {
        LOGP_LN("Communication with WiFi module failed!");
        // don't continue
        while (true);
    }

    String fv = WiFi.firmwareVersion();
    if (fv < WIFI_FIRMWARE_LATEST_VERSION) {
        LOGP_LN("Please upgrade the firmware!");
    }

    byte mac[6];
    WiFi.macAddress(mac);
    basic_net.mac.read(mac);
    if (!Flags::get(basic_net.flags, SERVER_FLAG_DHCP_ON)){    
        WiFi.config(basic_net.ip,
                    basic_net.dns,
                    basic_net.gateway,
                    basic_net.netmask);
    }

    start();
}


void WIFI_Service::start()
{
    // Connect to WPA/WPA2 network. Change this line if using open or WEP network:
    //WiFi.begin(MY_SSID, MY_PASSWORD);
    WiFi.begin(wifi_net.ssid, wifi_net.password);
    wifi_on = true;
    if (SYSLOGP_INFO){
        SYSLOGP("WiFi connect...");
        SYSLOGP_END;
    }
}

void WIFI_Service::stop()
{
    wifi_on = false;
}

void WIFI_Service::timed_off()
{
    if (check_off_time()) stop();
}

void WIFI_Service::timed_on()
{
    if (check_on_time()) start();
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
            printWifiStatus();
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
    }
}

#endif // USE_WIFI
