/* 
 * File:   uart.h
 * Author: HP
 *
 * Created on April 20, 2026, 12:58 PM
 */

#ifndef UART_H
#define	UART_H

void init_uart(void);

void uart_transmit_char(unsigned char ch);
void uart_transmit_str(unsigned char *str);
unsigned char uart_receive(void);

#endif	/* UART_H */

