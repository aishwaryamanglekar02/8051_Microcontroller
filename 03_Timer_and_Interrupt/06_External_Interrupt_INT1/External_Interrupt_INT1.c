
#include <reg51.h>

sbit LED = P1^0;

void external_interrupt1(void) interrupt 2
{
    LED = !LED;
}

void main()
{
    LED = 0;

    IT1 = 1;       // Falling edge trigger

    EX1 = 1;       // Enable INT1

    EA = 1;        // Enable global interrupts

    while(1)
    {
        // Wait for external interrupt
    }
}
