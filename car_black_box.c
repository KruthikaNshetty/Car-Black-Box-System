#include <xc.h>
#include "adc.h"
#include "clcd.h"
#include "ds1307.h"
#include "i2c.h"
#include "car_black_box.h"
#include "matrix_keypad.h"
#include "eeprom.h"
#include "uart.h"

unsigned char clock_reg[3],time[9];
unsigned char speed, cur_gear_ind, prev_gear_ind = 0 , flag = 0, time_field = 0;
extern unsigned char event_index;
volatile unsigned char field = 0;
unsigned char gear[8][3] = {"GN","G1","G2","G3","G4","G5","GR","_c"};
unsigned char menu[4][13] = {"view log","clear log","download log", "set time log"};


uint16_t get_speed()
{
    // Implement the speed function
    return (read_adc(CHANNEL4) *99)/1023;
    
}

unsigned char get_gear_pos(const unsigned char key)
{
    // Implement the gear function
    static unsigned char i = 0,mode = 0;
 
    if(key == SW1)
        {
            if(mode == 1)
            {
                i = 0;
                mode = 0;
            }
            else
            {
                if(i < 6)
                    i++;
            }
        }
        else if(key == SW2)
        {
            if(mode == 1)
            {
                i = 0;
                mode = 0;
            }
            else
            {
                if(i > 0)
                    i--;
            }
            
        }
        else if(key == SW3)
        {
            mode = 1;
            i = 7;
        }
        return i;
}

static void get_time(void)
{
	clock_reg[0] = read_ds1307(HOUR_ADDR);
	clock_reg[1] = read_ds1307(MIN_ADDR);
	clock_reg[2] = read_ds1307(SEC_ADDR);

	if (clock_reg[0] & 0x40)
	{
		time[0] = '0' + ((clock_reg[0] >> 4) & 0x01);
		time[1] = '0' + (clock_reg[0] & 0x0F);
	}
	else
	{
		time[0] = '0' + ((clock_reg[0] >> 4) & 0x03);
		time[1] = '0' + (clock_reg[0] & 0x0F);
	}
	time[2] = ':';
	time[3] = '0' + ((clock_reg[1] >> 4) & 0x0F);
	time[4] = '0' + (clock_reg[1] & 0x0F);
	time[5] = ':';
	time[6] = '0' + ((clock_reg[2] >> 4) & 0x0F);
	time[7] = '0' + (clock_reg[2] & 0x0F);
	time[8] = '\0';
}
void store_in_eeprom()
{
    unsigned char address = 0x00;
    address = address + (unsigned char)(event_index * 12);
    
        write_eeprom(address,(speed/10)+'0');
        address++;
        for(int i = 5000;i--;);
        write_eeprom(address,(speed%10)+'0');
        address++;
        for(int i = 5000;i--;);
        write_eeprom(address,gear[cur_gear_ind][0]);
        address++;
        for(int i = 5000;i--;);
        write_eeprom(address,gear[cur_gear_ind][1]);
        address++;
        for(int i = 5000;i--;);
        for(int i=0; i<8; i++)
        {
            write_eeprom(address,time[i]);
            address++;
            for(int i = 5000;i--;);
        }
        event_index++;
        if(event_index == 10)
            event_index = 0;
    
        write_eeprom(0x78,event_index);
        for(int i = 5000;i--;);
    
}

void dash_board_function(const unsigned char key)
{
    if(key == SW11)
    {
        flag = 1;
        return;
    }
    speed = get_speed();
    prev_gear_ind = cur_gear_ind;
    cur_gear_ind = get_gear_pos(key);
    get_time();
    
    if(prev_gear_ind != cur_gear_ind)
    {
        store_in_eeprom();
    }
    clcd_print("Spd:",LINE1(0));
    clcd_putch((speed / 10) % 10 + '0',LINE1(4));
    clcd_putch((speed % 10 ) + '0',LINE1(5));
    
    clcd_print(" Gear:",LINE1(6));
    clcd_print("    ",LINE1(12));
    clcd_print(gear[cur_gear_ind],LINE1(12));
    
    clcd_print("                ",LINE2(0));
    clcd_print(time, LINE2(0));
}

void menu_screen_function(const unsigned char key)
{
    static unsigned char point_position = 0,menu_ind = 0,menu_flag = 0;
    
    if(key == SW1)
    {
        if(point_position == 0)
        {
            point_position = 1;
            menu_flag++;
        }
        else
        {
            if(menu_flag < 3)
                menu_flag++;
            if(menu_ind < 2)
                menu_ind++;
        }
    }
    else if(key == SW2)
    {
        if(menu_flag > 0)
        {
            menu_flag--;
            if(menu_ind > 0)
                menu_ind--;
            else 
                point_position = 0;
        }
    }
    else if(key == SW11)
    {
        if(menu_flag == 0)
            flag = 2;
        else if(menu_flag == 1)
            flag = 3;
        else if(menu_flag == 2)
            flag = 4;
        else if(menu_flag == 3)
            flag = 5;
        
        return;
    }
    else if(key == SW12)
    {
        flag = 0;
        menu_ind = 0;
        menu_flag = 0;
        point_position = 0;
        return;
    }
    
    if(point_position == 0)
    {
        clcd_print("* ",LINE1(0));
        clcd_print("  ",LINE2(0));
    }
    else
    {
        clcd_print("  ",LINE1(0));
        clcd_print("* ",LINE2(0));   
    }
    clcd_print("              ",LINE1(2));
    clcd_print(menu[menu_ind],LINE1(2));
    clcd_print("              ",LINE2(2));
    clcd_print(menu[menu_ind+1],LINE2(2));
 
}

void view_log(const unsigned char key)
{
   static unsigned char view_index = 0;
   unsigned char address = 0x00, view[15];
   
   if(key == SW1)
   {
       if(view_index < event_index)
           view_index++;
   }
   else if(key == SW2)
   {
       if(view_index > 0)
           view_index--;
   }
   else if(key == SW12)
   {
       view_index = 0;
       flag = 1;
       return;
   }
   address = address + view_index * 12;
   clcd_putch((view_index / 10) + '0',LINE1(0));
   clcd_putch((view_index % 10) + '0',LINE1(1));
   clcd_print(" Spd Gear Time",LINE1(2));
   if(event_index == 0)
   {
       clcd_print("No data         ",LINE2(0));
   }
   else
   {
   for(int i = 0;i < 14; i++)
   {
       if(i == 2 || i == 5)
           view[i] = ' ';
       else
       {
            view[i] = read_eeprom(address);
            address++;
       }
   }
   view[14] = '\0';
   clcd_print("                ",LINE2(0));
   clcd_print(view,LINE2(0));
   }
}

void clear_log(const unsigned char key)
{
    if(key == SW12)
    {
        flag = 1;
        return;
    }
    clcd_print("                ",LINE1(0));
    clcd_print("                ",LINE2(0));
    clcd_print("Clear log ",LINE1(4));
    
    if(event_index == 0)
    {
        
        clcd_print("NO data  ",LINE2(4));
    }
    else
    {
        event_index = 0;
        write_eeprom(0x78,event_index);
        clcd_print("clear log done",LINE2(2));
    }
}

void download_log(const unsigned char key)
{
    static unsigned char already_downloaded = 0;
    unsigned char address = 0x00, download[15];
    if(key == SW12)
    {
        flag = 1;
        already_downloaded = 0;
        return;
    }
    clcd_print("download log    ",LINE1(0));
    
    if(already_downloaded)
    {
        clcd_print("download done   ",LINE2(0));
        return;
    }
    if(event_index == 0)
    {
        clcd_print("No data         ",LINE2(0));
        return;
    }
    for(int i = 0; i < event_index; i++)
    {
       for(int j = 0;j < 14; j++)
       {
            if(j == 2 || j == 5)
                download[j] = ' ';
            else
            {
                download[j] = read_eeprom(address);
                address++;
            }
        }
        download[14] = '\0';
        uart_transmit_str(download);
        uart_transmit_str("\n\r");
    }
    clcd_print("download done   ",LINE2(0));
    already_downloaded = 1;
}

void set_time_log(const unsigned char key)
{
    static unsigned char hour, minute,sec, once = 0;
    unsigned char sec_bcd,min_bcd,hour_bcd;
    
    if(once == 0)
    {
        once = 1;
        get_time();
        hour = (time[0] - '0') * 10 + (time[1] - '0');
        minute = (time[3] - '0') * 10 + (time[4] - '0');
        sec = (time[6] - '0') * 10 + (time[7] - '0');
        time_field = 0;
    }
    if(key == SW1)
    {
        if(time_field == 0)
        {
            hour++;
            if(hour == 24)
                hour = 0;
        }
        else if(time_field == 1)
        {
            minute++;
            if(minute == 60)
                minute = 0;
        }
        else if(time_field == 2)
        {
            sec++;
            if(sec == 60)
                sec = 0;
        }
    }
    else if(key == SW2)
    {
        time_field++;
        if(time_field == 3)
            time_field = 0;
    }
    else if(key == SW11)
    {
        once = 0;
        sec_bcd = ((sec / 10) << 4 ) | (sec % 10);
        min_bcd = ((minute / 10) << 4) | (minute % 10);
        hour_bcd = ((hour / 10) << 4) | (hour % 10);
        write_ds1307(0x00,sec_bcd&0x7F);
        write_ds1307(0x01,min_bcd&0x7F);
        write_ds1307(0x02,hour_bcd&0x3F);
        flag = 1;
        return;
    }
    else if(key == SW12)
    {
        flag = 1;
        once = 0;
        return;
    }
    clcd_print("      Time      ",LINE1(0));
    clcd_putch((hour / 10)+ '0',LINE2(0));
    clcd_putch((hour % 10)+ '0',LINE2(1));
    clcd_putch(':',LINE2(2));
    clcd_putch((minute / 10)+ '0',LINE2(3));
    clcd_putch((minute % 10)+ '0',LINE2(4));
    clcd_putch(':',LINE2(5));
    clcd_putch((sec / 10)+ '0',LINE2(6));
    clcd_putch((sec % 10)+ '0',LINE2(7));
    clcd_print("        ",LINE2(8));
    
    if(field == 0)
    {
        if(time_field == 0)
        {
            clcd_print("  ",LINE2(0));
        }
        else if(time_field == 1)
        {
            clcd_print("  ",LINE2(3));
        }
        else if(time_field == 2)
        {
            clcd_print("  ",LINE2(6));
        }
        
    }
   
}


void process_function_data(const unsigned char key)
{
   
    if(flag == 0)
    {
        dash_board_function(key); 
    }
    else if(flag == 1)
    {
        menu_screen_function(key);
    }
    else if(flag == 2)
    {
        view_log(key);
    }
    else if(flag == 3)
    {
        clear_log(key);
    }
    else if(flag == 4)
    {
        download_log(key);
    }
    else if(flag == 5)
    {
        set_time_log(key);
    }
}