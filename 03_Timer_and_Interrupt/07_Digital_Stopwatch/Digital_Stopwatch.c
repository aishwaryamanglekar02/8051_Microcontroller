
#include <reg51.h>

#define LCD P2

sbit RS = P2^0;
sbit EN = P2^1;

sbit START = P3^0;
sbit STOP  = P3^1;
sbit RESET = P3^5;

unsigned int count = 0;
unsigned char running = 0;
unsigned char tenth = 0;
unsigned char seconds = 0;
unsigned char minutes = 0;

void lcd_cmd(unsigned char cmd)
{
    RS = 0;
    LCD = (cmd & 0xF0) | 0x08;
    EN = 1;
    EN = 0;

    LCD = ((cmd << 4) & 0xF0) | 0x08;
    EN = 1;
    EN = 0;
}

void lcd_data(unsigned char dat)
{
    RS = 1;
    LCD = (dat & 0xF0) | 0x09;
    EN = 1;
    EN = 0;

    LCD = ((dat << 4) & 0xF0) | 0x09;
    EN = 1;
    EN = 0;
}

void lcd_init()
{
    lcd_cmd(0x02);
    lcd_cmd(0x28);
    lcd_cmd(0x0C);
    lcd_cmd(0x06);
    lcd_cmd(0x01);
}

void display()
{
    unsigned char m, s, t;

    m = minutes;
    s = seconds;
    t = tenth;

    lcd_cmd(0x80);

    lcd_data('0' + m / 10);
    lcd_data('0' + m % 10);
    lcd_data(':');

    lcd_data('0' + s / 10);
    lcd_data('0' + s % 10);
    lcd_data('.');

    lcd_data('0' + t);
}

void timer0_init()
{
    TMOD = 0x01;

    // Approximately 10 ms at 11.0592 MHz
    TH0 = 0xDC;
    TL0 = 0x00;

    ET0 = 1;
    EA = 1;
    TR0 = 1;
}

void timer0_ISR(void) interrupt 1
{
    TH0 = 0xDC;
    TL0 = 0x00;

    if(running)
    {
        count++;

        if(count >= 10)
        {
            count = 0;
            tenth++;

            if(tenth >= 10)
            {
                tenth = 0;
                seconds++;

                if(seconds >= 60)
                {
                    seconds = 0;
                    minutes++;
                }
            }
        }
    }
}

void main()
{
    lcd_init();

    timer0_init();

    while(1)
    {
        if(START == 0)
        {
            running = 1;
        }

        if(STOP == 0)
        {
            running = 0;
        }

        if(RESET == 0)
        {
            running = 0;
            count = 0;
            tenth = 0;
            seconds = 0;
            minutes = 0;
        }

        display();
    }
}
