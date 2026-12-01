#ifndef M_SERVO_CONTROL_H_
#define M_SERVO_CONTROL_H_

#include <Task.h>
#include <Servo.h>
#include "Application.h"

class ServoControl : public Task
{
private:
    Servo servoX;           //create a servo object
    Servo servoY;           //create a servo object
    Servo servoZ;           //create a servo object
    Servo servoA;           //create a servo object

    int angleX_ist = 90;              // variable to hold the angle for the servo motor
    int angleY_ist = 90;              // variable to hold the angle for the servo motor
    int angleZ_ist = 90;              // variable to hold the angle for the servo motor
    int angleA_ist = 90;              // variable to hold the angle for the servo motor

public:
    int angleX_soll = 90;              // variable to hold the angle for the servo motor
    int angleY_soll = 90;              // variable to hold the angle for the servo motor
    int angleZ_soll = 90;              // variable to hold the angle for the servo motor
    int angleA_soll = 90;              // variable to hold the angle for the servo motor

    ServoControl():Task(SERVO_CONTROL_TASK_INTERVAL){};
    void setup();
    void run();
};

extern ServoControl servocontrol;

#endif //M_SERVO_CONTROL_H_
