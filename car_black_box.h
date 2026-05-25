/* 
 * File:   menu_screen.h
 * Author: HP
 *
 * Created on May 10, 2026, 12:22 PM
 */

#ifndef MENU_SCREEN_H
#define	MENU_SCREEN_H

#include <stdint.h>

uint16_t get_speed();
unsigned char get_gear_pos(const unsigned char key);
static void get_time(void);
void store_in_eeprom();
void dash_board_function(const unsigned char key);
void menu_screen_function(const unsigned char key);
void view_log(const unsigned char key);
void clear_log(const unsigned char key);
void download_log(const unsigned char key);
void set_time_log(const unsigned char key);
void process_function_data(const unsigned char key);


#endif	/* MENU_SCREEN_H */

