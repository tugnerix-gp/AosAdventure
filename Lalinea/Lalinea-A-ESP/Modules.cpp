#include "Modules.h"


EspSoftwareSerial::UART SoftSerial;

Hcom hcom;
HostCom hostcom(&SoftSerial, &hcom);
AppSettings appset;
Telnetserver telnet;
NtpClient ntpclient;
