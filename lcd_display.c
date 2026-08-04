
Lcd display · C
/* ==========================================================================
 * File   : lcd_display.c
 * Purpose: Implements the keypad-driven settings menu shown on the LCD.
 *          Lets the user edit RTC date/time, edit/view the temperature
 *          setpoint, and provides a generic numeric-entry helper
 *          (ip_keypad) used throughout the menu for reading numbers
 *          typed on the 4x4 keypad.
 * ========================================================================== */
 
#include<lpc21xx.h>
#include<stdio.h>
#include "delay.h"
#include"lcd_defines.h"
#include "cust_lcd.h"
#include "rtc.h"
#include "i2c.h"
#include "eeprom.h"
#include "esp01.h"
#include "uart.h"
#include"keypad_defines.h"
#include"delay.h"
#include"menu.h"
int count=0;
 
/* --------------------------------------------------------------------------
 * Main settings menu, entered when the external interrupt switch is
 * pressed. Displays options:
 *   1. EDIT     -> edit RTC date/time sub-menu
 *   2. SP       -> set a new temperature setpoint (stored in EEPROM)
 *   3. DISPSP   -> display current setpoint
 *   4. EXIT     -> exit the menu and resume normal operation
 * -------------------------------------------------------------------------- */
void menu(unsigned int *temp, int *sec, int *min, int *hour,int *day, int *mon, int *year, int *dow)
{
 
        int ch, tmenu,dtemp,itemp;
 
        //("****editing mode activated****\r\n");
        while (1)
        {
                cmd_lcd(0x01);
 
                cmd_lcd(0x80);
                string_lcd("1.EDIT  2.SP");
 
                cmd_lcd(0xc0);
                string_lcd("3.DISPSP  4.EXIT");
 
                while (col_stat());
 
                ch = key_val();
 
                /* Option 1: Enter date/time edit sub-menu */
                if (ch == 1)
                {
                        while (!col_stat());
 
                        /* Sub-menu: 1.Hour 2.Min 3.Sec 4.Date 5.Month 6.Year 7.Day 8.Exit */
                        while (1)
                        {
                                cmd_lcd(0x01);
 
                                cmd_lcd(0x80);
                                string_lcd("1.H 2.M 3.S 4.D");
								cmd_lcd(0xc0);
                                string_lcd("5.M6.Y 7.DAY 8.E");
						 
                                while (col_stat());
 
                                tmenu = key_val();
								     
                                /* Edit hour (valid range 0-23) */
                                if (tmenu == 1)
                                {
 
                                        while (!col_stat());
 
						
                                        cmd_lcd(0x01);
                                        cmd_lcd(0x80);
                                        string_lcd("hour(0-23)");
 
 
                                       *hour = ip_keypad(0,24); //1 one
 
                                        if (*hour > 23)
                                        {
								
                                                cmd_lcd(0x01);
                                                cmd_lcd(0x80);
                                                string_lcd("out of range");
                                                cmd_lcd(0xc0);
                                                string_lcd("range is (0-23)");
 
                                                delay_ms(1000);
                                        }
                                        else if((*hour)!=-1)
                                        {
                                                 set_time_info(sec,min,hour);
                                        }
                                }
 
                               /* Edit minute (valid range 0-59) */
                               else if (tmenu == 2)
                                {
                                        while (!col_stat());
 
                                        cmd_lcd(0x01);
                                        cmd_lcd(0x80);
                                        string_lcd("enter min");
 
                                        *min = ip_keypad(0,60);
 
                                        if (*min > 59)
                                        {
                                                cmd_lcd(0x01);
                                                cmd_lcd(0x80);
                                                string_lcd("out of range");
                                                cmd_lcd(0xc0);
                                                string_lcd("range is (0-59)");
                                                delay_ms(300);
                                        }
                                        else if((*min)!=-1)
                                        {
                                                 set_time_info(sec,min,hour);
                                        }
                                }
 
                                /* Edit seconds (valid range 0-59) */
                                else if (tmenu == 3)
                                {
                                        while (!col_stat());
 
                                        cmd_lcd(0x01);
                                        cmd_lcd(0x80);
                                        string_lcd("enter seconds");
 
                                        *sec = ip_keypad(0,60);
 
                                        if (*sec > 59)
                                        {
                                                cmd_lcd(0x01);
                                                cmd_lcd(0x80);
                                                string_lcd("out of range");
                                                cmd_lcd(0xc0);
                                                string_lcd("range is (0-59)");
                                                delay_ms(300);
                                        }
                                        else if((*sec)!=-1)
                                        {
                                                set_time_info(sec,min,hour);
                                        }
                                }
 
                                /* Edit date/day-of-month (valid range 1-31) */
                                else if (tmenu == 4)
                                {
                                        while (!col_stat());
 
                                        cmd_lcd(0x01);
                                        cmd_lcd(0x80);
                                        string_lcd("enter date");
 
                                        *day = ip_keypad(1,31);
 
                                        if (*day > 31)
                                        {
                                                cmd_lcd(0x01);
                                                cmd_lcd(0x80);
                                                string_lcd("out of range");
                                                cmd_lcd(0xc0);
                                                string_lcd("range is (1-31)");
                                                delay_ms(300);
                                        }
                                        else if((*day)!=-1)
                                        {
                                                set_date_info(day, mon, year);
                                        }
                                }
 
                                /* Edit month (valid range 1-12) */
                                else if (tmenu == 5)
                                {
                                        while (!col_stat());
 
                                        cmd_lcd(0x01);
                                        cmd_lcd(0x80);
                                        string_lcd("enter month");
 
                                        *mon = ip_keypad(1,12);
 
                                        if (*mon > 12)
                                        {
                                                cmd_lcd(0x01);
                                                cmd_lcd(0x80);
                                                string_lcd("out of range");
                                                cmd_lcd(0xc0);
                                                string_lcd("range is (1-12)");
                                                delay_ms(300);
                                        }
                                        else if((*mon)!=-1)
                                        {
                                                set_date_info(day, mon, year);
                                        }
                                }
 
                                /* Edit year */
                                else if (tmenu == 6)
                                {
                                        while (!col_stat());
 
                                        cmd_lcd(0x01);
                                        cmd_lcd(0x80);
                                        string_lcd("enter year");
 
                                        *year = ip_keypad(0,9999);
 
                                        set_date_info(day, mon, year);
                                }
 
                                /* Edit week day (valid range 0-6) */
                                else if (tmenu == 7)
                                {
                                        while (!col_stat());
 
                                        cmd_lcd(0x01);
                                        cmd_lcd(0x80);
                                        string_lcd("enter week(0-6)");
 
                                        *dow = ip_keypad(0,6);
 
                                        if (*dow > 6)
                                        {
                                                cmd_lcd(0x01);
                                                cmd_lcd(0x80);
                                                string_lcd("out of range");
                                                cmd_lcd(0xc0);
                                                string_lcd("range is (0-6)");
                                                delay_ms(300);
                                        }
                                        else if((*dow)!=-1)
                                        {
                                                set_week(dow);
                                        }
                                }
 
                                /* Option 8: exit date/time edit sub-menu */
                                if (tmenu == 8)
                                {
                          //              string_uart("****time editing mode closed****\r\n");
                                        break;
                                }
                        }
                }
			 
                /* Option 2: Enter and save a new temperature setpoint (0-150) */
                else if (ch == 2)
                {
                        while (!col_stat());
 
                        cmd_lcd(0x01);
                        cmd_lcd(0x80);
                        string_lcd("enter setpoint");
 
                        itemp = ip_keypad(0,150);
                        if(itemp==-1)
                                continue;
                        else if(itemp>150)
                        {
                                cmd_lcd(0x01);
                                cmd_lcd(0x80);
                                string_lcd("out of range");
                                cmd_lcd(0xc0);
                                string_lcd("range is (0-150)");
                                delay_ms(300);
                        }
                        else
                           /* Valid setpoint: store to EEPROM and push update to ThingSpeak */
                           {
                                *temp=itemp;
                                 cmd_lcd(0x01);
                                 string_lcd("uploading");
                                 cmd_lcd(0xc0);
                                 string_lcd("set point..");
                                 byte_write(0x50,0x77,*temp);
                                 update_data(2,(*temp));
                                  cmd_lcd(0x01);
                             }
                }
 
                /* Option 3: Display the currently stored setpoint until '#' pressed */
                else if (ch == 3)
                {
                        while (!col_stat());
                        cmd_lcd(0x01);
                        while(1)
                        {
                                while(!col_stat());
                                cmd_lcd(0x80);
                                string_lcd("setpoint=");
                                int_lcd((*temp));
                                data_lcd(0);
                                data_lcd('C');
                                cmd_lcd(0xc0);
                                string_lcd("#.EXIT");
                                while(col_stat());
                                dtemp=key_val();
                                while(!col_stat());
                                if(dtemp=='#')
                                        break;
                        }
                }  
                /* Option 4: Exit the menu */
                else if (ch == 4)
                {
                        while (!col_stat());
                        break;
                }
        }
}
 
 
/* --------------------------------------------------------------------------
 * Generic helper to read a numeric value typed on the keypad.
 * min, max -> not used for range clamping here (range checked by caller);
 *             kept as parameters for interface consistency.
 * Supports 'D' as backspace and '#' as enter/confirm.
 * Returns the typed value, or -1 if nothing was typed before '#'.
 * -------------------------------------------------------------------------- */
 int ip_keypad(int min,int max)
{
        int val = 0;
        int stop;
        int typed=0;
 
        cmd_lcd(0xc0);
 
        while (1)
        {
                while (col_stat());
 
                stop = key_val();
 
                while (!col_stat());
 
                if (stop == '#')
                        break;
                /* 'D' pressed: treat as backspace, remove last entered digit */
                if(stop=='D')
                {
                        val=val/10;
 
                        cmd_lcd(0xc0);
                        string_lcd("                ");
                        cmd_lcd(0xc0);
                        int_lcd(val);
                        if(typed>0)
                                typed--;
                        continue;
                }
			    
                /* Append newly pressed digit to the current value */
                val = val * 10 + stop;
			 if(val>max)
			 {
			 	
			 	cmd_lcd(0x01);
				cmd_lcd(0x80);
			 	string_lcd("out of range");
				 break;
			 }
                cmd_lcd(0xc0);
                string_lcd("                ");
 
                cmd_lcd(0xc0);
                int_lcd(val);
                typed++;
        }
 
        if(typed==0)
                return -1;
        else
                return val;
}
 
