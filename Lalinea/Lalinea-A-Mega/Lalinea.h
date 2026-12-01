
#ifndef LALINEA_MEGA_H_
#define LALINEA_MEGA_H_

#include <DebugPrint.h>

#ifndef APP_LALINEA
#error wrong APP defined
#endif

#include <Arduino_Mega_2560.h>


enum APP_E_NUM {
    E_NUM_APPLICATION = E_NUM_APP,
    E_NUM_IR,
    E_NUM_LS,
    E_NUM_MC,
    E_NUM_LF
};



#define TASK_INTERVAL_CONTROL_PANEL (200L) // blink run LED
#define TASK_INTERVAL_HCOM (200L) // 1 sec, 200 * 5 (HCOM_TOGGLE_RANGE)
#define TASK_INTERVAL_SONIC (100L) // 0.1 sec
#define TASK_INTERVAL_MAN_CONTROL (20L) // milli sec
#define TASK_INTERVAL_LINE_TEST (3000L) // milli sec


/* ---------- PORTS ----------------------------------------------------- */

#define servo_port PORT_1          // Me Port

/* Me Port 2: Motor Port not used */

/* Me Port 3: yellow and red LED  
   use PORT_3 to use the Pin 13 which is the BUILDIN_LED (yellow LED) */
#define runled_port PORT_3



/* Me Port 4:
 * infrared receiver uses software serial which needs special pins
 * with the arduino mega!
 * Me Port 14 for Mega2560, use A14 A15 (interrupt input pins)
 * (MeOrionMegamaik.h)
 */

//#define infrared_receiver_port PORT_4   // Me Port for Uno (MeOrion.h)
#define infrared_receiver_port PORT_14  // Me Port for Mega (MeOrionMegamaik.h)


/* Me Port 14:
 * Pegel Change Interrupt, es kann nur ein Interrupt benutzt werden!
 * Interrupt belegt wenn Software Serial auf PORT_14
 * PORT_4 = (D2, D8) D2 Interrupt kann verwendet werden, D8 hat keinen Interrupt!
 */

#define encoder_port PORT_4  // infrared_receiver_port PORT_14
//#define encoder_port PORT_14 // infrared_receiver_port PORT_6


/* Me Port 5: two wire interface */

#define line_sensor_port PORT_6          // Me Port

#define ultra_sonic_port PORT_7          // Me Port

/* Me Port 8: analog port not used */

/* ------------- END PORTS ------------------------------------------------- */

#define ANALOG_IN_0_LINE_1      A0   // PORT 6
#define ANALOG_IN_1_LINE_2      A1   // PORT 6
#define ANALOG_IN_2_USONIC      A2   // PORT 7
#define ANALOG_IN_3             A3   // PORT 8
#define ANALOG_IN_4_RANDOM_SEED      A4 // Arduino Mega 2560, A4, A5 sind nicht mit I2C belegt

#define POLOLU_SENSOR_LINE_1    A8
#define POLOLU_SENSOR_LINE_2    A9
#define POLOLU_SENSOR_LINE_3    A10
#define POLOLU_SENSOR_LINE_4    A11
#define POLOLU_SENSOR_LINE_5    A12
#define POLOLU_SENSOR_LINE_6    A13

#define INFRARED_RECEIVER_RX    A14   // PORT 14, Interrupt pin is needed!
#define INFRARED_RECEIVER_TX    A15   // PORT 15

#define POLOLU_SENSOR_CTRL      22

#endif // LALINEA_H_
