#define DEBUG

#include "Modules.h"

void Network::pinConfig()
{
    DEBUGP("Disable SD Card SPI, CS on pin: ");
    DEBUGP_VAR_LN(CS_SDCARD);
    
    pinMode(CS_SDCARD, OUTPUT);
    digitalWrite(CS_SDCARD, HIGH);

    DEBUGP("Enable ETH SPI, CS on pin: ");
    DEBUGP_VAR_LN(CS_ETHERNET);

    pinMode(CS_ETHERNET, OUTPUT);
    digitalWrite(CS_ETHERNET, HIGH);
}

void Network::setup()
{
    pinConfig();
    Ethernet.init(CS_ETHERNET);  // Most Arduino shields: Pin 10
    hostname = APP_NAME "-" + String(clients_net.mqtt_dev_id);
    delay(200); // wait for ethernet chip to initialize!
    connect();
}
