
#include <Flags.h>
#include <BasicNetSettings.h>
#include "Modules.h"
#include "ControlPanel.h"
#include "RTC.h"
#include "ShellCommands.h"

ShellCommands commands;
MShell mshell;

static int sysinfo(int argc, char** argv)
{
    char buf[32];
    shell.PRINT_LN(APP_INFO_STR);
    shell.PRINT("CPU MHz: ");
    shell.PRINT_VAR_LN(F_CPU / 1000000);
    shell.PRINT("Free stack: ");
    shell.PRINT_VAR_LN(panel.freeStack());
    shell.PRINT("Free heap: ");
    shell.PRINT_VAR_LN(panel.freeHeap());
    struct tm now = mosrtc.getDateTime();
    strftime(buf, sizeof(buf), DATE_PATTERN_Ymd, &now);
    shell.PRINT("Date: ");
    shell.PRINT_VAR_LN(buf);
    strftime(buf, sizeof(buf), TIME_PATTERN_HM, &now);
    shell.PRINT("Time: ");
    shell.PRINT_VAR_LN(buf);
    return 0;
}

static int dcmot(int argc, char** argv)
{
    if (argc >= 2){
        int speed = atoi(argv[1]);
        if (speed >= 0){
            if (speed > 255) speed = 255;
            dc_motor.forward(speed);
        } else {
            speed = -speed;
            if (speed > 255) speed = 255;
            dc_motor.backward(speed);
        }
    } else {
        dc_motor.stop();
    }
    return 0;
}    

static int servo(int argc, char** argv)
{
    if (argc >= 2){
        int pos = atoi(argv[1]);
        if (pos >= 0){
            if (pos > 60) pos = 60;
        } else {
            if (pos < -60) pos = -60;
        }
        rc_servo.set(pos+90);
    } else {
        rc_servo.set(90);
    }
    return 0;
}

static int stepper(int argc, char** argv)
{
    if (argc >= 2){
        int pos = atoi(argv[1]);
        if (pos >= 0){
            if (pos > 8000) pos = 8000;
        } else {
            if (pos < -8000) pos = -8000;
        }
        mos_stepper.move(pos);
    } else {
        mos_stepper.move(0);
    }
    return 0;
}

void ShellCommands::setup()
{
    mshell.setup(!Flags::get(basic_net.flags, SERVER_FLAG_TELNET_ON));
    shell.addCommand(F("sysinfo"),sysinfo);
    shell.addCommand(F("dcmot"),dcmot);
    shell.addCommand(F("servo"),servo);
    shell.addCommand(F("stepper"),stepper);
}

