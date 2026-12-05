#include <reg51.h>

sbit IN1 = P1^0;
sbit IN2 = P1^1;

void delay()
{
    unsigned int i,j;

    for(i=0;i<100;i++)
        for(j=0;j<1275;j++);
}

void main()
{
    while(1)
    {
        // Clockwise rotation
        IN1=1;
        IN2=0;

        delay();

        // Motor stop
        IN1=0;
        IN2=0;

        delay();

        // Reverse rotation
        IN1=0;
        IN2=1;

        delay();

        // Motor stop
        IN1=0;
        IN2=0;

        delay();
    }
}