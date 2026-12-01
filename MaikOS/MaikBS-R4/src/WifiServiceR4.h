/*
 * Network.h
 *
 *  Created on: 26.10.2023
 *      Author: maik
 */

#ifndef WIFI_SERVICE_R4_H_
#define WIFI_SERVICE_R4_H_

#include <MOS_Boards.h>

#ifdef USE_WIFI

#include <Arduino.h>
#include <WiFiS3.h>
#include <WiFiClient.h>
#include <Task.h>
#include <NetService.h>
#include <WifiNetSettings.h>


class WIFI_Service : public NET_Service, public Task
{
private:
    void printWifiStatus();
    void timed_on();
    void timed_off();
    void connect();
    void run();

protected:
    virtual bool check_on_time() = 0;
    virtual bool check_off_time() = 0;
    virtual void start();
    virtual void stop();

public:
    bool wifi_on = false;

    WIFI_Service():Task(TASK_INTERVAL_NET_LINK){};
    void setup();
    void loop();

};

#endif // USE_WIFI
#endif
