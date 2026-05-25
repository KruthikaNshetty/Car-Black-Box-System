
#include<xc.h>
#include "timer0.h"
extern volatile unsigned char field;
void __interrupt() isr(void)
{
    static unsigned int count = 0;

    if(TMR0IF == 1)
    {
        TMR0 = TMR0 + 8;
        if(count++ == 20000)
        {
            count = 0;
            field = !field;
        }

        TMR0IF = 0;
    }
}

