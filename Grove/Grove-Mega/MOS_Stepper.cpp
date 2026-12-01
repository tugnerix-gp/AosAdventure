#include "Modules.h"
#include <AccelStepper.h>
#include <MultiStepper.h>

// Define the stepper motor and the pins that is connected to
static AccelStepper stepper1(1, STEPPER_STEP_PIN, STEPPER_DIR_PIN); // (Typeof driver: with 2 pins, STEP, DIR)

static MultiStepper stepperControl;  // Create instance of MultiStepper

void MOS_Stepper::setup()
{
    pinMode(STEPPER_M1_PIN, OUTPUT);
    pinMode(STEPPER_M2_PIN, OUTPUT);
    pinMode(STEPPER_M3_PIN, OUTPUT);

    // Microstepping
    // M1, M2, M3
    // L, L, L = 1 Steps (Full); 200 Steps / Rotation
    // H, L, L = 1/2 Steps (Half); 400 Steps
    // L, H, L = 1/4 Steps; 800 Steps
    // H, H, L = 1/8 Steps; 1600 Steps
    // L, L, H = 1/16 Steps; 3200 Steps
    digitalWrite(STEPPER_M1_PIN, LOW);
    digitalWrite(STEPPER_M2_PIN, HIGH);
    digitalWrite(STEPPER_M3_PIN, LOW);


    /* The Stepper Moter draws current when it is not running and gets hot,
     * so disable it when it is not running.(if mechanical load allows it)
     * The sleep pin would also turn of the electronics,
     * but takes time to reinitialize when waken up. So we use enable pin.
     */
    pinMode(STEPPER_ENABLE_PIN, OUTPUT);
    digitalWrite(STEPPER_ENABLE_PIN, HIGH); // Disable Stepper
    stepper1.setMaxSpeed(1000); // Set maximum speed value for the stepper
    // Adding the steppers to the stepperControl instance for multi stepper control
    stepperControl.addStepper(stepper1);
}

void MOS_Stepper::loop()
{
    if (panel.button1_state_pressed){
        digitalWrite(STEPPER_ENABLE_PIN, LOW); // Enable Stepper
        // Store the target positions in the "gotopostion" array
        position[0] = 800;  // 800 steps - full rotation with quater-step resolution
        
        stepperControl.moveTo(position); // Calculates the required speed for all motors
        stepperControl.runSpeedToPosition(); // Blocks until all steppers are in position
        digitalWrite(STEPPER_ENABLE_PIN, HIGH); // Disable Stepper
    } else
    if (panel.button2_state_pressed){
        digitalWrite(STEPPER_ENABLE_PIN, LOW); // Enable Stepper
        // Store the target positions in the "gotopostion" array
        position[0] = 0;  
        
        stepperControl.moveTo(position); // Calculates the required speed for all motors
        stepperControl.runSpeedToPosition(); // Blocks until all steppers are in position
        digitalWrite(STEPPER_ENABLE_PIN, HIGH); // Disable Stepper
    }
}
