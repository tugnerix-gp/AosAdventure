
#include "Modules.h"

EspSoftwareSerial::UART SoftSerial;

Hcom hcom;
HostCom hostcom(&SoftSerial, &hcom);

Error error;
ControlPanel panel;
SDCard sdcard;
Settings settings;
NtpClient ntpclient;
MqttClient mqttclient;
M_Network network;
Telnetserver telnet;
Syslog syslog;
