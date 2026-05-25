#include "uart.h"
#include <xc.h>

void init_uart(void)
{
    TRISC6 = 0;
    TRISC7 = 1;
    
    //transmit confiuration
    
    TX9 = 0;//parity disabled
    
    TXEN = 1;//transmit enabled
    
    SYNC = 0;//asynchronous mode
    
    BRGH = 1;//high speed baud rate
    
    //reciever configuration
    
    SPEN = 1;// Serial port enabled
    
    RX9 = 0;//parity bit disabled
    
    CREN = 1;//Enables receiver
    
    //baud rate configuration
    
    BRG16 = 0;// 8-bit Baud Rate Generator
    
    
    ABDEN = 0; //disable auto baud rate detect
    
    SPBRG = 129;//to achieve 9600 baud rate
}

void uart_tarnsmit_char(unsigned char ch)
{
    while(!TXIF);
    
    TXREG = ch;
        
    
}
void uart_transmit_str(unsigned char *str)
{
    while(*str != '\0')
    {
        uart_tarnsmit_char(*str);
        str++;
    }
}

unsigned char uart_receive(void)
{
    while(!RCIF);
    
    return RCREG;
}



