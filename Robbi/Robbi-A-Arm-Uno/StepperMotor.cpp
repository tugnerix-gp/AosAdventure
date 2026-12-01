
// Motor Driver: DRV8825

//#define DEBUG

#include <Arduino.h>
#include <AccelStepper.h>
#include <MultiStepper.h>
#include "Application.h"
#include "StepperMotor.h"


static AccelStepper stepper_X(1, X_STEP_PIN, X_DIR_PIN);
static AccelStepper stepper_Y(1, Y_STEP_PIN, Y_DIR_PIN);
static AccelStepper stepper_Z(1, Z_STEP_PIN, Z_DIR_PIN);
static MultiStepper stepperControl;  // Create instance of MultiStepper

StepperMotor stepper_motor;


void StepperMotor::setup()
{
    /* The Stepper Moter draws current when it is not running and gets hot,
     * so disable it when it is not running.(if mechanical load allows it)
     * The sleep pin would also turn of the electronics,
     * but takes time to reinitialize when waken up. So we use enable pin.
     */
    pinMode(CNC_ENABLE_PIN, OUTPUT);
    digitalWrite(CNC_ENABLE_PIN, HIGH); // Disable Stepper
    stepper_X.setMaxSpeed(100); // Set maximum speed value for the stepper
    stepper_Y.setMaxSpeed(100); // Set maximum speed value for the stepper
    stepper_Z.setMaxSpeed(100); // Set maximum speed value for the stepper
    /* Adding the steppers to the stepperControl instance for multi stepper control
     */
    stepperControl.addStepper(stepper_X);
    stepperControl.addStepper(stepper_Y);
    stepperControl.addStepper(stepper_Z);
    digitalWrite(CNC_ENABLE_PIN, LOW); // Enable Stepper
}

void StepperMotor::pos(int x, int y, int z)
{
    // Store the target positions in the "gotopostion" array
    position[0] += x;  // 800 steps - full rotation with quater-step resolution
    position[1] += y;  // 800 steps - full rotation with quater-step resolution
    position[2] += z;  // 800 steps - full rotation with quater-step resolution
    
    stepperControl.moveTo(position); // Calculates the required speed for all motors
    stepperControl.runSpeedToPosition(); // Blocks until all steppers are in position
}
