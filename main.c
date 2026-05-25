/*
 * File:   main.c
 * Author: HP
 *
 * Created on May 8, 2026, 2:02 PM
 */


#include <xc.h>
#include "matrix_keypad.h"
#include "adc.h"
#include "clcd.h"
#include "i2c.h"
#include "car_black_box.h"
#include "ds1307.h"
#include "eeprom.h"
#include "uart.h"

unsigned char event_index = 0;

void init_config()
{
    init_i2c();
    init_adc();
    init_matrix_keypad();
    init_ds1307();
    init_clcd();
    init_uart();
}

void main(void) 
{
    init_config();
    unsigned char key;
    event_index = read_eeprom(0x78);
    while(1)
    {
        key = read_matrix_keypad(EDGE);
        process_function_data(key);

    }
    return;
}
