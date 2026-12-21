#include "Modules.h"


EspSoftwareSerial::UART SoftSerial;

Hcom hcom;
HostComMaster hostcom(&SoftSerial, &hcom);
AppSettings appset;
Telnetserver telnet;
NtpClient ntpclient;
