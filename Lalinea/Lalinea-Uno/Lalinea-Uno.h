
#ifndef LALINEA_UNO_H_
#define LALINEA_UNO_H_

#include <DebugPrint.h>

#ifndef APP_LALINEA
#error wrong APP defined
#endif

#include <Arduino_Uno_R3.h>

enum APP_E_NUM {
    E_NUM_APPLICATION = E_NUM_APP,
    E_NUM_IR,
    E_NUM_LS,
    E_NUM_MC,
    E_NUM_LF
};

#define TASK_INTERVAL_CONTROL_PANEL (200L) // blink run LED
#define TASK_INTERVAL_SONIC (100L) // 0.1 sec
#define TASK_INTERVAL_MAN_CONTROL (20L) // milli sec
#define TASK_INTERVAL_LINE_TEST (3000L) // milli sec


/* ---------- PORTS ----------------------------------------------------- */

#define servo_port PORT_1                // Me Port Pin: 11, 10

/* Me Port 2: Motor Port not used */
//#define hcom_port PORT_2                 // Me Port Pin: 3, 9

/* Me Port 3: yellow and red LED  
   use PORT_3 to use the Pin 13 which is the BUILDIN_LED (yellow LED) */
#define runled_port PORT_3               // Me Port Pin: 12, 13

#define infrared_receiver_port PORT_4    // Me Port Pin: 8, 2

/* Me Port 5: two wire interface */      // Me Port Pin: -, -; SDA,SCL only

#define line_sensor_port PORT_6          // Me Port Pin: A2, A3 

#define ultra_sonic_port PORT_7          // Me Port Pin: -, A1

/* Me Port 8: analog port not used */    // Me Port Pin: -, A0

/* ------------- END PORTS ------------------------------------------------- */


#define ANALOG_IN_3             A0   // PORT 8

/* not useable analog Pins */
#define ANALOG_IN_2_USONIC      A1   // PORT 7
#define ANALOG_IN_0_LINE_1      A2   // PORT 6
#define ANALOG_IN_1_LINE_2      A3   // PORT 6




#endif
