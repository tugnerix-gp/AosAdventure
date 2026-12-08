#include "Modules.h"

EspSoftwareSerial::UART SoftSerial;

Hcom hcom;
HostComMaster hostcom(&SoftSerial, &hcom);
Relay relay;
Logger logger;
Display display;
Telnetserver telnet;
NtpClient ntpclient;
