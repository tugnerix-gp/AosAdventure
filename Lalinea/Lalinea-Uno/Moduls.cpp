#include "Moduls.h"


DC_motor dc_motor;
MakeblockSensor makeblock;
MAN_control man;
Follower follower;
Error error;
UltraSonic sonic;
LineSensor line;
InfraredReceiver receiver;
ControlPanel panel(runled_port);
Settings settings;
AppSettings appset;
