#include <reg51.h>

sbit ADC_WR = P3^6;
sbit ADC_RD = P3^7;
sbit ADC_INTR = P3^2;

sbit RS = P2^0;
sbit EN = P2^1;

unsigned char adc_value;
unsigned int temperature;

void delay_ms(unsigned int ms)
{
    unsigned int i,j;

    for(i=0; i<ms; i++)
        for(j=0; j<123; j++);
}

void LCD_Write(unsigned char value, bit rs)
{
    P2 = (P2 & 0x03) | (value & 0xF0);
    RS = rs;
    EN = 1;
    delay_ms(1);
    EN = 0;

    P2 = (P2 & 0x03) | ((value << 4) & 0xF0);
    RS = rs;
    EN = 1;
    delay_ms(1);
    EN = 0;
}

void LCD_Command(unsigned char cmd)
{
    LCD_Write(cmd,0);
}

void LCD_Data(unsigned char dat)
{
    LCD_Write(dat,1);
}

void LCD_Init()
{
    delay_ms(20);

    LCD_Command(0x02);
    LCD_Command(0x28);
    LCD_Command(0x0C);
    LCD_Command(0x06);
    LCD_Command(0x01);

    delay_ms(5);
}

void LCD_String(char *str)
{
    while(*str)
        LCD_Data(*str++);
}

void LCD_Number(unsigned int num)
{
    LCD_Data((num/100)%10 + '0');
    LCD_Data((num/10)%10 + '0');
    LCD_Data(num%10 + '0');
}

unsigned char ADC_Read()
{
    unsigned char value;
    unsigned int timeout;

    ADC_RD = 1;
    ADC_WR = 1;

    ADC_WR = 0;
    delay_ms(1);
    ADC_WR = 1;

    timeout = 0;

    while(ADC_INTR == 1)
    {
        timeout++;

        if(timeout > 50000)
            return 0;
    }

    ADC_RD = 0;
    value = P1;
    ADC_RD = 1;

    return value;
}

void main()
{
    P1 = 0xFF;

    ADC_WR = 1;
    ADC_RD = 1;

    LCD_Init();

    while(1)
    {
        adc_value = ADC_Read();

        temperature =
        ((unsigned int)adc_value * 500) / 255;

        LCD_Command(0x80);
        LCD_String("TEMPERATURE:");

        LCD_Command(0xC0);
        LCD_Number(temperature);
        LCD_String(" C");

        delay_ms(300);
    }
}