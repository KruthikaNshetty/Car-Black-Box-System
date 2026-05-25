/* 
 * File:   adc.h
 * Author: HP
 *
 * Created on April 15, 2026, 2:41 PM
 */

#ifndef ADC_H
#define	ADC_H

void init_adc(void);
unsigned int read_adc(unsigned char channel);

#define CHANNEL0 0
#define CHANNEL1 1
#define CHANNEL2 2
#define CHANNEL3 3
#define CHANNEL4 4
#define CHANNEL5 5
#define CHANNEL6 6
#define CHANNEL7 7
#define CHANNEL8 8
#define CHANNEL9 9
#define CHANNEL10 10


#endif	/* ADC_H */

