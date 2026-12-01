//#define DEBUG

#include "Joystick.h"
#include "M_ServoControl.h"
#include "DC_Motor.h"


Joystick joystick;

void Joystick::setup()
{
    // BUTTON SETUP 
  
    // SELECT ONE OF THE FOLLOWING :
    // 1) IF YOUR BUTTON HAS AN INTERNAL PULL-UP
    // button.attach( BUTTON_PIN ,  INPUT_PULLUP ); // USE INTERNAL PULL-UP
    // 2) IF YOUR BUTTON USES AN EXTERNAL PULL-UP
    //button.attach( BUTTON_PIN, INPUT ); // USE EXTERNAL PULL-UP

    button1.attach( JOYSTICK_RIGHT_BUTTON, INPUT);
    button2.attach( JOYSTICK_LEFT_BUTTON, INPUT);

    // DEBOUNCE INTERVAL IN MILLISECONDS
    button1.interval(20L); 
    button2.interval(20L); 

    // INDICATE THAT THE LOW STATE CORRESPONDS TO PHYSICALLY PRESSING THE BUTTON
    button1.setPressedState(HIGH); 
    button2.setPressedState(HIGH); 
}


void Joystick::run()
{
    X1 = analogRead(JOYSTICK_RIGHT_X); 
    Y1 = analogRead(JOYSTICK_RIGHT_Y); 
    X2 = analogRead(JOYSTICK_LEFT_X); 
    Y2 = analogRead(JOYSTICK_LEFT_Y);

    DEBUGP("X1=");
    DEBUGP_VAR_LN(X1);
    DEBUGP("Y1=");
    DEBUGP_VAR_LN(Y1);
    DEBUGP("X2=");
    DEBUGP_VAR_LN(X2);
    DEBUGP("Y2=");
    DEBUGP_VAR_LN(Y2);

    // UPDATE THE BUTTON
    // YOU MUST CALL THIS EVERY LOOP
    button1.update();
    button2.update();

    if (button1.pressed()) state = JS_DRIVE; 
    if (button2.pressed()) state = JS_SERVO; 
        
    if (state == JS_DRIVE) {
        int speed = Y1 / 2 - 256;
        int turn = X1 / 2 - 256;
        int speed_R = speed + turn;
        int speed_L = speed - turn;
        if (speed_R > 0){
            if (speed_R > 255) speed_R = 255;
            dc_motor.B_backward(speed_R);
        } else {
            if (speed_R < -255) speed_R = -255;
            dc_motor.B_forward(-speed_R);
        }
        if (speed_L > 0){
            if (speed_L > 255) speed_L = 255;
            dc_motor.A_backward(speed_L);
        } else {
            if (speed_L < -255) speed_L = -255;
            dc_motor.A_forward(-speed_L);
        }
        
    } else {
        dc_motor.stop();
        servocontrol.angleX_soll = (Y1 * 180L) / 1023;
        servocontrol.angleY_soll = (X1 * 180L) / 1023;
        servocontrol.angleZ_soll = (Y2 * 180L) / 1023;
        servocontrol.angleA_soll = (X2 * 180L) / 1023;
    }
}
