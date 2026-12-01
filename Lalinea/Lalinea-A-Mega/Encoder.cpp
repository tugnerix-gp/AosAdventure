//#define DEBUG

#include "Encoder.h"
#include "Moduls.h"

static volatile long sensor1_counter = 0;
static volatile long sensor2_counter = 0;
static volatile bool dir = true; 

// PCINT (Pegel Change Interrupt wird von Software Serial verwendet! */    
/*
ISR(PCINT2_vect)
{
    if(PINK & B00000001)
    {        
        if(dir) ++sensor1_counter;
        else --sensor1_counter;
    }
    if(PINK & B00000010)
    {
        if(dir) ++sensor2_counter;
        else --sensor2_counter;
    }
}
*/


// Da PCINT nicht funktioniert verwenden wir den D2 Interrupt und nur einen Encoder Sensor!
/*
static void sensor1_ISR()
{
    if(dir) ++sensor1_counter;
    else --sensor1_counter;
}
*/

static void sensor2_ISR()
{
    if(dir) ++sensor2_counter;
    else --sensor2_counter;
}


Encoder::Encoder()
:
    Task(10000),
    port(encoder_port)
{
}


/*
`RISING`, welches einen Interrupt auf einer ansteigenden Flanke des Interrupt Pin aktiviert,
`FALLING`, welches bei einer abfallenden Flanke aktiviert wird,
`CHANGE`, was auf jede Änderung des Wertes eines Interrupt Pins reagiert,
`LOW`, der immer auslöst, wenn der Pin geringe Spannung aufweist.
*/

void Encoder::setup()
{ 
    pinMode(sensor1pin, INPUT);
    pinMode(sensor2pin, INPUT);

// PCINT (Pegel Change Interrupt wird von Software Serial verwendet! */    
/*    
    //Set PCIE2 to enable PCMSK2 scan.
    PCICR |= (1 << PCIE2);
    PCMSK2 |= (1 << PCINT20); 	//Set PCINT20 (A12) to trigger an interrupt on state change.
    PCMSK2 |= (1 << PCINT21);	//Set PCINT21 (A13) to trigger an interrupt on state change.
*/

    // Da PCINT nicht funktioniert verwenden wir den D2 Interrupt und nur einen Encoder Sensor!
    // Attach an interrupt to the ISR vector
    //attachInterrupt(digitalPinToInterrupt(sensor1pin), sensor1_ISR, FALLING); // D8 Kein Interrupt verfuegbar
    attachInterrupt(digitalPinToInterrupt(sensor2pin), sensor2_ISR, FALLING); // Int 0 am Pin 2 (D2)
} 

void Encoder::run()
{
    DEBUGP("Counter 1: ");
    DEBUGP_VAR_LN(get_counter_1());
    DEBUGP("Counter 2: ");
    DEBUGP_VAR_LN(get_counter_2());
}

long Encoder::get_counter_1()
{
    long c;
    cli();
    c = sensor1_counter;
    sei();
    return c;
}

long Encoder::get_counter_2()
{
    long c;
    cli();
    c = sensor2_counter;
    sei();
    return c;
}

void Encoder::set_dir(bool direction)
{
    cli();
    dir = direction;
    sei();
}
