/* 
 * File:   eeprom.h
 * Author: HP
 *
 * Created on May 10, 2026, 7:25 PM
 */

#ifndef EEPROM_H
#define	EEPROM_H


#define SLAVE_READ		0xA1
#define SLAVE_WRITE		0xA0


void write_eeprom(unsigned char address1,  unsigned char data);
unsigned char read_eeprom(unsigned char address1);



#endif	/* EEPROM_H */

