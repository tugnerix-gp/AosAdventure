#include "Moduls.h"

DC_motor dc_motor;
MakeblockSensor makeblock;
PololuSensor pololu;
MAN_control man;
Follower follower;
UltraSonic sonic;
LineSensor line;
InfraredReceiver receiver;
ControlPanel panel(runled_port);
Settings settings;
AppSettings appset;
Hcom hcom;
HostComSlave hostcom(&Serial1, &hcom);
Encoder encoder;
