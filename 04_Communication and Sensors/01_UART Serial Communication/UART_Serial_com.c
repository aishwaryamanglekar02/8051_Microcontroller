#include <reg51.h>

void UART_Init()
{
    TMOD = 0x20;  // Timer 1, Mode 2
    TH1 = 0xFD;   // 9600 baud at 11.0592 MHz
    SCON = 0x50;  // UART Mode 1
    TR1 = 1;      // Start Timer 1
}

void UART_Tx(char ch)
{
    SBUF = ch;
    while(TI == 0);
    TI = 0;
}

char UART_Rx()
{
    char ch;

    while(RI == 0);
    ch = SBUF;
    RI = 0;

    return ch;
}

void main()
{
    char received;

    UART_Init();

    while(1)
    {
        received = UART_Rx();
        UART_Tx(received);
    }
}