
#include <Flags.h>
#include <MaikOS_NET.h>
#include <SimpleSerialShell.h>
#include <BasicNetSettings.h>
#include <DebugPrint.h>
#include <SyslogPrint.h>
#include "Telnetserver.h"
#include "TelnetFilterStream.h"


#if (defined USE_ETHERNET)
static EthernetClient client;
#elif (defined USE_WIFI)
static WiFiClient client;
#endif
static TelnetFilterStream telnetStream{client}; 

static bool client_started = false;

// quit telnet session
static int quit(int argc, char **argv) {
    if (client_started){
        client_started = false;
        client.PRINT_LN("\nBye.\n");
        client.stop();
    }
    return 0;
}

Telnetserver::Telnetserver()
:
server(TCP_TELNET_PORT)
{
}

void Telnetserver::setup()
{
    if (Flags::get(basic_net.flags, SERVER_FLAG_TELNET_ON)){
        server.begin();
#if (defined BS_LWIP_STACK)
        server.setNoDelay(true); // TODO: notwendig?
#endif
        server_started = true;
        if (SYSLOGP_INFO){
            SYSLOGP("TELNET server ON");
            SYSLOGP_END;
        }
        shell.echoOn = false;
        addCommands();
    } else {
        if (SYSLOGP_INFO){
            SYSLOGP("TELNET server OFF");
            SYSLOGP_END;
        }
    }
}

void Telnetserver::loop()
{
    if (maik_net.net_service->link){
        if (server_started){
            handleClient();
        }
    }
}

void Telnetserver::addCommands()
{
    shell.addCommand(F("quit"),quit);
} 

void Telnetserver::handleClient()
{
    // listen for incoming clients
#if (defined BS_LWIP_STACK)
    if (server.hasClient() && !client_started) {
        client = server.accept();
#else
   if (server.available() && !client_started) {
        client = server.available();
#endif        
        if (!client) return;
        client_started = true;
        DEBUGP_LN("new telnet client");
        client.PRINT_LN("");
        client.PRINT_VAR_LN(maik_net.net_service->hostname);
        client.PRINT_LN("type help for help");
        telnetStream.reset();
        shell.attach(telnetStream);
    }

   if (client_started) {
       if (client.connected()) {
           if (telnetStream.available()) {
               shell.executeIfInput();
           }
       } else {
           DEBUGP_LN("close telnet client");
           client.stop();
           client_started = false;
       }
   }
}
