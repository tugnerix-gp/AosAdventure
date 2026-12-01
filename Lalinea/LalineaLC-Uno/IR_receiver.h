

#ifndef MOS_IR_RECEIVER_H_
#define MOS_IR_RECEIVER_H_

#define  IR_MAIN_MENU           0  /* Hauptmenue */
#define  IR_MANUEL_CONTROL      1  /* steuerung des Roboters per IR Fernbedienung */
#define  IR_LINE_FOLLOWER       2  /* Line Follower Betrieb */
#define  IR_KEEP_DIST           3  /* Roboter folgt (hält immer die gleiche Distanz) */
#define  IR_OBSTACLE_AVOID      4  /* Roboter weicht Hindernissen aus */
#define  IR_LINE_SENSOR_TEST    5  /* Test Line Sensor */

class InfraredReceiver
{
private:
    uint8_t state = IR_MAIN_MENU;
    
    void print_key(uint8_t code);
    void handle_command(uint8_t command);

public:
    void setup();
    void loop();
};




#endif // IR_RECEIVER_H_
