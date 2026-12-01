#define DEBUG

#include "Application.h"
#include "M_ServoControl.h"

ServoControl servocontrol;

void ServoControl::setup() {
    servoX.attach(SERVO_X_PIN);
    servoY.attach(SERVO_Y_PIN);
    servoZ.attach(SERVO_Z_PIN);
    servoA.attach(SERVO_A_PIN);
}

void ServoControl::run() {
    // set the servo position
    if (angleX_ist < angleX_soll) angleX_ist++;
    if (angleX_ist > angleX_soll) angleX_ist--;
    if (angleY_ist < angleY_soll) angleY_ist++;
    if (angleY_ist > angleY_soll) angleY_ist--;
    if (angleZ_ist < angleZ_soll) angleZ_ist++;
    if (angleZ_ist > angleZ_soll) angleZ_ist--;
    if (angleA_ist < angleA_soll) angleA_ist++;
    if (angleA_ist > angleA_soll) angleA_ist--;
    servoX.write(angleX_ist);
    servoY.write(angleY_ist);
    servoZ.write(angleZ_ist);
    servoA.write(angleA_soll);
}
