#include <reg51.h>

sbit SERVO = P1^0;

void delay_timer(unsigned int us)
{
    unsigned long ticks;
    unsigned int reload;

    ticks = ((unsigned long)us * 9216UL) / 10000UL;

    reload = 65536UL - ticks;

    TH0 = reload >> 8;
    TL0 = reload & 0xFF;

    TF0 = 0;
    TR0 = 1;

    while(TF0 == 0);

    TR0 = 0;
    TF0 = 0;
}

void servo_position(unsigned int pulse)
{
    SERVO = 1;
    delay_timer(pulse);

    SERVO = 0;
    delay_timer(20000-pulse);
}

void main()
{
    unsigned int i;

    TMOD = 0x01;

    while(1)
    {
        // Approximately 0 degrees
        for(i=0;i<25;i++)
            servo_position(1000);

        // Approximately 90 degrees
        for(i=0;i<25;i++)
            servo_position(1500);

        // Approximately 180 degrees
        for(i=0;i<25;i++)
            servo_position(2000);
    }
}