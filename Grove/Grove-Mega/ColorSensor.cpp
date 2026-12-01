#include "Modules.h"


void ColorSensor::setup()
{
}

void ColorSensor::read()
{
    // der Konstruktor von GroveColorSensor darf nicht aufgerufen werden
    // bevor Wire.begin() aufgefufen wurde!
    // GroveColorSensor muss daher als locale variable angelegt werden!
    // besser wäre es die lib zu ändern und statt den Konstruktor eine setup() funktion
    // zu verwenden!
    GroveColorSensor sensor; 

    sensor.ledStatus = 1; // turn on color sensor led
    delay(100);
    sensor.readRGB(&red, &green, &blue);		//Read RGB values to variables.
    delay(300);
    sensor.ledStatus = 0; // turn off color sensor led
    sensor.clearInterrupt();
}
