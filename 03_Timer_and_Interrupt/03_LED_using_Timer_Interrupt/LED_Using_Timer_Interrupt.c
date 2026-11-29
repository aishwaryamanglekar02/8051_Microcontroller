#include <reg51.h>

sbit LED = P1^0;

unsigned int count = 0;
void Timer0_ISR(void) interrupt 1
{
    TH0 = 0x4C;
    TL0 = 0x00;

    count++;
    if(count >= 10)
    {
        LED = ~LED;
        count = 0;
    }
}

void main()
{
    LED = 0;
    TMOD = 0x01;

    TH0 = 0x4C;
    TL0 = 0x00;

    ET0 = 1;
    EA = 1;

    TR0 = 1;

    while(1)
    {
       
        // LED operation is controlled by interrupt.
    }
}
