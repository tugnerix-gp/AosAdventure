
#include <Flags.h>
#include "Application.h"
#include "ShellCommands.h"
#include "ControlPanel.h"
#include "Settings.h"
#include "DC_Motor.h"

ShellCommands commands;
MShell mshell;

static int sysinfo(int argc, char** argv)
{
    shell.PRINT_LN(APP_INFO_STR);
    shell.PRINT("CPU MHz: ");
    shell.PRINT_VAR_LN(F_CPU / 1000000);
    shell.PRINT("Free mem: ");
    shell.PRINT_VAR_LN(panel.freeRam());
    return 0;
};

static int save(int argc, char **argv) {
    settings.write();
    return 0;
}

static int dummy(int argc, char **argv) {
    if (argc > 1){
        settings.app.dummy = atoi(argv[1]);
    }
    shell.PRINT("Dummy = ");
    shell.PRINT_VAR_LN(settings.app.dummy);
    return 0;
}

static int motStop(int argc, char **argv) {
    dc_motor.stop();
    return 0;
}

static int motF(int argc, char **argv) {
    if (argc == 2){
        int speed = atoi(argv[1]);
        shell.PRINT("Forward Speed = ");
        shell.PRINT_VAR_LN(speed);
        dc_motor.A_forward(speed);
        dc_motor.B_forward(speed);
    }
    return 0;
}

static int motB(int argc, char **argv) {
    if (argc == 2){
        int speed = atoi(argv[1]);
        shell.PRINT("Backward Speed = ");
        shell.PRINT_VAR_LN(speed);
        dc_motor.A_backward(speed);
        dc_motor.B_backward(speed);
    }
    return 0;
}

static int motR(int argc, char **argv) {
    if (argc == 2){
        int speed = atoi(argv[1]);
        shell.PRINT("Turn Right Speed = ");
        shell.PRINT_VAR_LN(speed);
        dc_motor.B_backward(speed);
        dc_motor.A_forward(speed);
    }
    return 0;
}

static int motL(int argc, char **argv) {
    if (argc == 2){
        int speed = atoi(argv[1]);
        shell.PRINT("Turn Left Speed = ");
        shell.PRINT_VAR_LN(speed);
        dc_motor.B_forward(speed);
        dc_motor.A_backward(speed);
    }
    return 0;
}

void ShellCommands::setup()
{
    mshell.setup(true);
    shell.addCommand(F("sysinfo"),sysinfo);
    shell.addCommand(F("save"),save);
    shell.addCommand(F("dummy"),dummy);
    shell.addCommand(F("motStop"),motStop);
    shell.addCommand(F("motF"),motF);
    shell.addCommand(F("motB"),motB);
    shell.addCommand(F("motR"),motR);
    shell.addCommand(F("motL"),motL);
}
