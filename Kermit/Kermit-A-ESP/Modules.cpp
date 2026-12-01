#include "Modules.h"

EspSoftwareSerial::UART SoftSerial;

Hcom hcom;
HostCom hostcom(&SoftSerial, &hcom);
Relay relay;
Logger logger;
Display display;
Telnetserver telnet;
NtpClient ntpclient;
