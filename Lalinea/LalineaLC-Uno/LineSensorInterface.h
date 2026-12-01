#ifndef LINE_SENSOR_INTERFACE_H_
#define LINE_SENSOR_INTERFACE_H_

/* The read functions return the sensor state.
 * If no line is detected, LINE_POS_NO_LINE is returned
 * and position is set to CENTER.
 * If a valid line is detected, LINE_POS_VALID is returned
 * and the position of the line is returned in the parameter pos.
 * 
 * Line Position return Value:
 *  _____________
 * |_____________| 
 * ^      ^      ^
 *        0     
 * LEFT        RIGHT
 */

enum LINE_POS_STATE{
    LINE_POS_NO_LINE,
    LINE_POS_VALID
};

#define LINE_POS_LEFT    -500                 // Line is left of center
#define LINE_POS_RIGHT   500                  // Line is right of center
#define LINE_POS_CENTER  0
#define LINE_POS_RANGE   (LINE_POS_RIGHT - LINE_POS_LEFT) 


class LineSensorInterface
{
public:
    virtual enum LINE_POS_STATE read(int16_t *pos) = 0;
};

#endif
