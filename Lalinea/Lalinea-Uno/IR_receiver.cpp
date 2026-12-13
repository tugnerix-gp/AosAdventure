#define DEBUG 

#include <SoftwareSerial.h> // is needed by IR Receiver !!!
#include "Lalinea-Uno.h"
#include "Moduls.h"

/*
#define IR_BUTTON_POWER     (0x45)
#define IR_BUTTON_A         (0x45)

#define IR_BUTTON_B         (0x46)

#define IR_BUTTON_MENU      (0x47)
#define IR_BUTTON_C         (0x47)

#define IR_BUTTON_TEST      (0x44)
#define IR_BUTTON_D         (0x44)

#define IR_BUTTON_PLUS      (0x40)
#define IR_BUTTON_UP        (0x40)

#define IR_BUTTON_RETURN    (0x43)
#define IR_BUTTON_E         (0x43)

#define IR_BUTTON_PREVIOUS  (0x07)
#define IR_BUTTON_LEFT      (0x07)

#define IR_BUTTON_PLAY      (0x15)
#define IR_BUTTON_SETTING   (0x15)

#define IR_BUTTON_NEXT      (0x09)
#define IR_BUTTON_RIGHT     (0x09)

#define IR_BUTTON_MINUS     (0x19)
#define IR_BUTTON_DOWN      (0x19)

#define IR_BUTTON_CLR       (0x0D)
#define IR_BUTTON_F         (0x0D)
*/



InfraredReceiver::InfraredReceiver()
:
infraredReceiverDecode(infrared_receiver_port)
{

}

void InfraredReceiver::setup() {
	LOGP_LN("MAIN_MENU");
	infraredReceiverDecode.begin();
}

void InfraredReceiver::print_key(uint8_t code)
{
	switch(code)
	{
	case IR_BUTTON_POWER: DEBUGP_LN("I/O"); break;  // I/O Button
	case IR_BUTTON_B: DEBUGP_LN("P B"); break;  // 
	case IR_BUTTON_MENU: DEBUGP_LN("MENU"); break;  // Menu Button
	case IR_BUTTON_TEST: DEBUGP_LN("TEST"); break;  // Test Button
	case IR_BUTTON_RETURN: DEBUGP_LN("RETURN"); break;  // Back Button
	case IR_BUTTON_CLR: DEBUGP_LN("CLR"); break;  // C Button
	case IR_BUTTON_PLAY: DEBUGP_LN("PLAY"); break;  // Play Button
	case IR_BUTTON_UP: DEBUGP_LN("UP"); break;
	case IR_BUTTON_DOWN: DEBUGP_LN("DOWN"); break;
	case IR_BUTTON_LEFT: DEBUGP_LN("LEFT"); break;
	case IR_BUTTON_RIGHT: DEBUGP_LN("RIGHT"); break;
	case IR_BUTTON_0: DEBUGP_LN("0"); break;
	case IR_BUTTON_1: DEBUGP_LN("1"); break;
	case IR_BUTTON_2: DEBUGP_LN("2"); break;
	case IR_BUTTON_3: DEBUGP_LN("3"); break;
	case IR_BUTTON_4: DEBUGP_LN("4"); break;
	case IR_BUTTON_5: DEBUGP_LN("5"); break;
	case IR_BUTTON_6: DEBUGP_LN("6"); break;
	case IR_BUTTON_7: DEBUGP_LN("7"); break;
	case IR_BUTTON_8: DEBUGP_LN("8"); break;
	case IR_BUTTON_9: DEBUGP_LN("9"); break;
	default:{
		//Error(E_NUM_IR); /* wir empfangen hier noch etwas */
		break;
	}
	}
}

void InfraredReceiver::loop()
{
	static uint8_t PrebuttonState = 0;

	uint8_t ReceiverCode;
	uint8_t buttonState;

	buttonState = infraredReceiverDecode.buttonState();
	if(PrebuttonState != buttonState)
	{
		PrebuttonState = buttonState;
		/* Button state changed */
		/* do something if needed */
	}

	switch (state)
	{
	case IR_MAIN_MENU:
	{
		if(infraredReceiverDecode.available())
		{
			ReceiverCode = infraredReceiverDecode.read();
			print_key(ReceiverCode);
			switch(ReceiverCode)
			{
			case IR_BUTTON_POWER:
			{
				error.reset();
				break;
			}
			case IR_BUTTON_1:
			{
				LOGP_LN("MANUEL CONTROL");
				state = IR_MANUEL_CONTROL;
                                man.start();
				break;
			}
			case IR_BUTTON_2:
			{
				LOGP_LN("LINE FOLLOWER");
				state = IR_LINE_FOLLOWER;
				break;
			}
			case IR_BUTTON_3:
			{
				LOGP_LN("LINE SENSOR TEST");
				state = IR_LINE_SENSOR_TEST;
				line.run_test = true;;
				break;
			}
			default:
			{
				break;
			}
			}
		}
		break;
	}
	case IR_MANUEL_CONTROL:
	{
		if(infraredReceiverDecode.available())
		{
			ReceiverCode = infraredReceiverDecode.read();
			print_key(ReceiverCode);
			switch(ReceiverCode)
			{
			case IR_BUTTON_1:
			{
				LOGP_LN("Forward left");
				man.control(M_FORWARD_LEFT);
				break;
			}
			case IR_BUTTON_2:
			{
				LOGP_LN("Drive Forward");
				man.control(M_FORWARD);
				break;
			}
			case IR_BUTTON_3:
			{
				LOGP_LN("Forward right");
				man.control(M_FORWARD_RIGHT);
				break;
			}
			case IR_BUTTON_4:
			{
				LOGP_LN("Turn Left");
				man.control(M_LEFT);
				break;
			}
			case IR_BUTTON_5:
			{
				LOGP_LN("Stop");
				man.control(M_STOP);
				break;
			}
			case IR_BUTTON_6:
			{
				LOGP_LN("Turn Right");
				man.control(M_RIGHT);
				break;
			}
			case IR_BUTTON_7:
			{
				LOGP_LN("Backward left");
				man.control(M_BACKWARD_LEFT);
				break;
			}
			case IR_BUTTON_8:
			{
				LOGP_LN("Drive Backward");
				man.control(M_BACKWARD);
				break;
			}
			case IR_BUTTON_9:
			{
				LOGP_LN("Backward right");
				man.control(M_BACKWARD_RIGHT);
				break;
			}
			case IR_BUTTON_MENU:
			{
				LOGP_LN("MAIN_MENU");
				state = IR_MAIN_MENU;
				man.control(M_STOP);
                                man.stop();
				break;
			}
			default:
			{
				break;
			}
			}
		}
		break;
	}
	case IR_LINE_FOLLOWER:
	{
		if(infraredReceiverDecode.available())
		{
			ReceiverCode = infraredReceiverDecode.read();
			print_key(ReceiverCode);
			switch(ReceiverCode)
			{
			case IR_BUTTON_1:
			{
				LOGP_LN("Start Robot");
				follower.start();
				break;
			}
			case IR_BUTTON_0:
			{
				LOGP_LN("Stop Robot");
				follower.stop();
				break;
			}
			case IR_BUTTON_MENU:
			{
				LOGP_LN("MAIN_MENU");
				state = IR_MAIN_MENU;
				break;
			}
			default:
			{
				break;
			}
			}
		}
		break;
	}
	case IR_LINE_SENSOR_TEST:
	{
		if(infraredReceiverDecode.available())
		{
			ReceiverCode = infraredReceiverDecode.read();
			print_key(ReceiverCode);
			switch(ReceiverCode)
			{
			case IR_BUTTON_MENU:
			{
				LOGP_LN("MAIN_MENU");
				line.run_test = false;
				state = IR_MAIN_MENU;
				break;
			}
			default:
			{
				break;
			}
			}
		}
		break;
	}
	default:
	{
		MOS_FATAL(E_NUM_IR);
		break;
	}
	}
}
