//#define DEBUG 


#include <Arduino.h>
#include <IRremote.hpp> // IRremote library
#include "Application.h"
#include "Moduls.h"

/*
 * Specify which protocol(s) should be used for decoding.
 * If no protocol is defined, all protocols (except Bang&Olufsen) are active.
 * This must be done before the #include <IRremote.hpp>
 */
//#define DECODE_DENON        // Includes Sharp
//#define DECODE_JVC
//#define DECODE_KASEIKYO
//#define DECODE_PANASONIC    // alias for DECODE_KASEIKYO
//#define DECODE_LG
#define DECODE_NEC          // Includes Apple and Onkyo. To enable all protocols , just comment/disable this line.
//#define DECODE_SAMSUNG
//#define DECODE_SONY
//#define DECODE_RC5
//#define DECODE_RC6

//#define DECODE_BOSEWAVE
//#define DECODE_LEGO_PF
//#define DECODE_MAGIQUEST
//#define DECODE_WHYNTER
//#define DECODE_FAST

//#define DECODE_DISTANCE_WIDTH // Universal decoder for pulse distance width protocols
//#define DECODE_HASH         // special decoder for all protocols

//#define DECODE_BEO          // This protocol must always be enabled manually, i.e. it is NOT enabled if no protocol is defined. It prevents decoding of SONY!

//#define DEBUG               // Activate this for lots of lovely debug output from the decoders.

//#define RAW_BUFFER_LENGTH  750 // For air condition remotes it requires 750. Default is 200.

/*
 * This include defines the actual pin number for pins like IR_RECEIVE_PIN, IR_SEND_PIN for many different boards and architectures
 */

#define IR_BUTTON_0       0x19
#define IR_BUTTON_1       0x45
#define IR_BUTTON_2       0x46
#define IR_BUTTON_3       0x47
#define IR_BUTTON_4       0x44
#define IR_BUTTON_5       0x40
#define IR_BUTTON_6       0x43
#define IR_BUTTON_7       0x7
#define IR_BUTTON_8       0x15
#define IR_BUTTON_9       0x9
#define IR_BUTTON_OK      0x1C
#define IR_BUTTON_UP      0x18
#define IR_BUTTON_DOWN    0x52
#define IR_BUTTON_LEFT    0x8
#define IR_BUTTON_RIGHT   0x5A
#define IR_BUTTON_ASTERIX 0x16
#define IR_BUTTON_HASH    0xD



void InfraredReceiver::setup() {

    // Start the receiver and if not 3. parameter specified,
    // take LED_BUILTIN pin from the internal boards definition as default feedback LED
    IrReceiver.begin(IR_RECEIVER_PIN, false);

    DEBUGP("Ready to receive IR signals ");
    //printActiveIRProtocols(&Serial);
    DEBUGP("at pin ");
    DEBUGP_VAR_LN(IR_RECEIVER_PIN);
    LOGP_LN("MAIN_MENU");
}

void InfraredReceiver::loop() {
    /*
     * Check if received data is available and if yes, try to decode it.
     * Decoded result is in the IrReceiver.decodedIRData structure.
     *
     * E.g. command is in IrReceiver.decodedIRData.command
     * address is in command is in IrReceiver.decodedIRData.address
     * and up to 32 bit raw data in IrReceiver.decodedIRData.decodedRawData
     */
    if (IrReceiver.decode()) {

        /*
         * Print a summary of received data
         */
        if (IrReceiver.decodedIRData.protocol == UNKNOWN) {
            DEBUGP_LN("IR noise");
            // We have an unknown protocol here, print extended info
            //IrReceiver.printIRResultRawFormatted(&Serial, true);
            //IrReceiver.resume(); // Do it here, to preserve raw data for printing with printIRResultRawFormatted()
            //Serial.println();
        } else {
            IrReceiver.resume(); // Early enable receiving of the next IR frame
            //IrReceiver.printIRResultShort(&Serial);
            //IrReceiver.printIRSendUsage(&Serial);
            //Serial.println();
            handle_command(IrReceiver.decodedIRData.command);
        }
    }
}


void InfraredReceiver::print_key(uint8_t code)
{
    switch(code)
    {
	case IR_BUTTON_OK: DEBUGP_LN("OK"); break;
	case IR_BUTTON_UP: DEBUGP_LN("Up"); break;
	case IR_BUTTON_DOWN: DEBUGP_LN("Down"); break;
	case IR_BUTTON_LEFT: DEBUGP_LN("Left"); break;
	case IR_BUTTON_RIGHT: DEBUGP_LN("Right"); break;
	case IR_BUTTON_ASTERIX: DEBUGP_LN("*"); break;
	case IR_BUTTON_HASH: DEBUGP_LN("#"); break;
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



void InfraredReceiver::handle_command(uint8_t command)
{
    print_key(command);
    switch (state)
    {
    case IR_MAIN_MENU:
    {
        switch(command)
        {
        case IR_BUTTON_HASH:
            error.reset();
            break;
        case IR_BUTTON_1:
            LOGP_LN("MANUEL CONTROL");
            man.start();
            state = IR_MANUEL_CONTROL;
            break;
        case IR_BUTTON_2:
            LOGP_LN("LINE FOLLOWER");
            state = IR_LINE_FOLLOWER;
            break;
        case IR_BUTTON_3:
            LOGP_LN("LINE SENSOR TEST");
            state = IR_LINE_SENSOR_TEST;
            line.run_test = true;;
            break;
        default:
            break;
        }
        break;
    }
    case IR_MANUEL_CONTROL:
    {
        switch(command)
        {
        case IR_BUTTON_1:
            LOGP_LN("Forward left");
            man.control(M_FORWARD_LEFT);
            break;
        case IR_BUTTON_2:
            LOGP_LN("Drive Forward");
            man.control(M_FORWARD);
            break;
        case IR_BUTTON_3:
            LOGP_LN("Forward right");
            man.control(M_FORWARD_RIGHT);
            break;
        case IR_BUTTON_4:
            LOGP_LN("Turn Left");
            man.control(M_LEFT);
            break;
        case IR_BUTTON_5:
            LOGP_LN("Stop");
            man.control(M_STOP);
            break;
        case IR_BUTTON_6:
            LOGP_LN("Turn Right");
            man.control(M_RIGHT);
            break;
        case IR_BUTTON_7:
            LOGP_LN("Backward left");
            man.control(M_BACKWARD_LEFT);
            break;
        case IR_BUTTON_8:
            LOGP_LN("Drive Backward");
            man.control(M_BACKWARD);
            break;
        case IR_BUTTON_9:
            LOGP_LN("Backward right");
            man.control(M_BACKWARD_RIGHT);
            break;
        case IR_BUTTON_ASTERIX:
            LOGP_LN("MAIN_MENU");
            man.stop();
            state = IR_MAIN_MENU;
            break;
        default:
            break;
        }
        break;
    }
    case IR_LINE_FOLLOWER:
    {
        switch(command)
        {
        case IR_BUTTON_1:
            LOGP_LN("Start Robot");
            follower.start();
            break;
        case IR_BUTTON_0:
            LOGP_LN("Stop Robot");
            follower.stop();
            break;
        case IR_BUTTON_ASTERIX:
            LOGP_LN("MAIN_MENU");
            state = IR_MAIN_MENU;
            break;
        default:
            break;
        }
        break;
    }
    case IR_LINE_SENSOR_TEST:
    {
        switch(command)
        {
        case IR_BUTTON_ASTERIX:
            LOGP_LN("MAIN_MENU");
            line.run_test = false;
            state = IR_MAIN_MENU;
            break;
        default:
            break;
        }
        break;
    }
    default:
        MOS_FATAL(E_NUM_IR);
        break;
    }
}
