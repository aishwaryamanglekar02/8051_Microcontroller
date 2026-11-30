
#include <reg51.h>

sbit LED = P1^0;

void external_interrupt0(void) interrupt 0
{
    LED = !LED;
}

void main()
{
    LED = 0;

    IT0 = 1;       // Falling edge trigger

    EX0 = 1;       // Enable INT0

    EA = 1;        // Enable global interrupts

    while(1)
    {
        // Main program
    }
}
