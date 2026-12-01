
#include <Flags.h>
#include "Application.h"
#include "ShellCommands.h"
#include "ControlPanel.h"
#include "Settings.h"
#include "StepperMotor.h"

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

static int pos_x(int argc, char **argv) {
    if (argc == 2){
        int pos = atoi(argv[1]);
        shell.PRINT("X = ");
        shell.PRINT_VAR_LN(pos);
        stepper_motor.pos(pos, 0, 0);
    }
    return 0;
}

static int pos_y(int argc, char **argv) {
    if (argc == 2){
        int pos = atoi(argv[1]);
        shell.PRINT("Y = ");
        shell.PRINT_VAR_LN(pos);
        stepper_motor.pos(0, pos, 0);
    }
    return 0;
}

static int pos_z(int argc, char **argv) {
    if (argc == 2){
        int pos = atoi(argv[1]);
        shell.PRINT("Z = ");
        shell.PRINT_VAR_LN(pos);
        stepper_motor.pos(0, 0, pos);
    }
    return 0;
}

void ShellCommands::setup()
{
    mshell.setup(true);
    shell.addCommand(F("sysinfo"),sysinfo);
    shell.addCommand(F("save"),save);
    shell.addCommand(F("dummy"),dummy);
    shell.addCommand(F("x"),pos_x);
    shell.addCommand(F("y"),pos_y);
    shell.addCommand(F("z"),pos_z);
}
