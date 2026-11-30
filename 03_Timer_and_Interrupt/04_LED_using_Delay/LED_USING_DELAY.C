#include <reg51.h>

sbit LED = P1^0;

void timer0_delay()
{
    unsigned int i;

    for(i = 0; i < 1000; i++)
    {
        TMOD = 0x01;

        TH0 = 0xFC;
        TL0 = 0x66;

        TF0 = 0;
        TR0 = 1;

        while(TF0 == 0);

        TR0 = 0;
        TF0 = 0;
    }
}

void main()
{
    while(1)
    {
        LED = 1;
        timer0_delay();

        LED = 0;
        timer0_delay();
    }
}
