
#ifndef RC_SERVO_H_
#define RC_SERVO_H_

#include <MePort.h>
#include "Lalinea-Uno.h"

#define SERVO_MAX_ANGLE 60

class RCservo
{
private:
	//Parts required:Me RJ25 Adapter and two servo
	//Me RJ25 Adapter SLOT1 connect servo1,SLOT2 connect servo2,
	//The Me RJ25 Adapter module can connect to the port with yellow tag (PORT_3 to PROT_8).

	// Wir schliesen den Servo am Motor Port 1 oder 2 an
	// Der Unterschied ist das dort statt 5VDC die 7,2V Motor Versorgungsspannung anliegen
	// Für die Servo Motoren wird ein eigener Fixspannungsregler mit 5V verbaut


	/* Der Servo wird vom Ultra Sonic Sensor angesteuert weil er sich nicht bewegen darf wenn die Distanz gemessen wird. */

	const int8_t max_angle = SERVO_MAX_ANGLE;       /* Maximaler Ausschlag =  null_pos - max_angle   bis null_pos + max_angle. */
	const int8_t delta = 10;          /* Increment bei einem Aufruf */

	int16_t null_pos = 90;       /* Bereich geht von 0 - 180 Grad.  90 Grad ist die Nullposition für gerade aus fahren. */
	int16_t current_pos = null_pos;

	MePort port;

	Servo servo1;  // create servo object to control a servo

	int16_t servo1pin =  port.pin1(); //attaches the servo on PORT_1 SLOT1 to the servo object


public:

	RCservo();
	void setup();
	void set_angle(int16_t angle);
};


#endif // RC_SERVO_H_
