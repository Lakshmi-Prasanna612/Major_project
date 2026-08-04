/* ============================================================================
 * Project : Cloud-Connected Environmental Data Logger with Excel Reporting
 * File    : main.c
 * MCU     : NXP LPC2148 (ARM7TDMI-S)
 * ----------------------------------------------------------------------------
 * Description:
 *   Application entry point. Initializes all peripherals (LCD, UART,
 *   ADC, RTC, I2C/EEPROM, keypad, MQ-2 gas sensor, ESP01 Wi-Fi), joins
 *   the configured Wi-Fi network, then runs a continuous loop that:
 *     - Reads temperature (LM35) and gas/smoke status (MQ-2)
 *     - Displays date/time, temperature and gas status on the LCD
 *     - Uploads data to ThingSpeak periodically and on threshold events
 *     - Drives buzzer alerts and services the keypad settings menu
 * ============================================================================ */

//Header files
#include <lpc21xx.h>
#include "adc.h"
#include "lcd_defines.h"
#include "delay.h"
#include "rtc.h"
#include "cust_lcd.h"
#include "interrupt.h"
#include "keypad_defines.h"
#include "menu.h"
#include "i2c.h"
#include "eeprom.h"
#include "uart.h"
#include "mq2.h"
#include "esp01.h"

/* Buzzer pin definitions */
/* P0.30 -> drives the temperature-alert buzzer */
#define TEMP_BUZZER 30
/* P1.24 -> drives the gas/smoke-alert buzzer */
#define GAS_BUZZER  24
 
/* Global status variables */
/* Minute at which data was last pushed to the cloud (-1 = not yet uploaded) */
static int last_minute = -1;
/* Smoke status recorded on the previous loop pass, used for edge detection */
static int previous_smoke = 1;
/* Smoke status for the current loop pass */
static int smoke_state = 0;
/* Cloud upload interval, in minutes */
#define TIME 3

/* Raw ADC count from the LM35 temperature sensor */
int adc_value;
/* Set to 1 inside the EINT0 ISR (sw_pressed) when the config button is pressed */
int interrupt_flag = 0;
/* Snapshot of 'min' taken before opening the settings menu, used to detect
   whether the clock advanced while the menu was open */
int minute_backup = 0;

//char set_point = 32;
/* User-configurable temperature threshold (deg C) for buzzer / cloud alert */
unsigned int  set_point = 32;
/* Latest computed temperature reading, in degrees Celsius */
float temperature;

/* Main function starts here */
/* --------------------------------------------------------------------------
 * main(): one-time init (peripherals, RTC, Wi-Fi) followed by an
 * infinite sense -> display -> upload -> alert loop.
 * -------------------------------------------------------------------------- */
int main()
{       
/*variables of RTC*/
        /* Local variables to hold the current RTC seconds/min/hour/date/month/year/weekday */
		int sec;
        int min;
        int hour;
        int date;
        int month;
        int year;
        int week; 
        /* NOTE: 'min' is read here before set_time_info() below assigns it a real
           value, so this initializes last_minute from an uninitialized variable */
        last_minute = min;
/* Configure buzzer pins as GPIO */
        /* Clear PINSEL bits for both buzzer pins so they act as plain GPIO */
        PINSEL1 &= ~(3 << (2 * (TEMP_BUZZER - 16)));
        PINSEL2 &= ~(3 << (2 * (GAS_BUZZER - 16)));
/* Configure buzzer pins as output */
        /* Set both buzzer GPIO pins as outputs (IODIR = 1 => output) */
        IODIR0 |= (1 << TEMP_BUZZER);
        IODIR1 |= (1 << GAS_BUZZER);
   	   /* Configure and enable the EINT0 external interrupt (settings push-button) */
   	   init_interrupt();
/* Initialize all peripherals */							                      
        /* Initialize LCD controller (pin directions + LCD command sequence) */
        init_lcd();
        /* Initialize UART0 (used for ESP01 AT-command communication) */
        init_uart();
        /* Initialize on-chip ADC (used to sample the LM35 sensor) */
        init_adc();
        /* Initialize the RTC peripheral/clock source */
        init_rtc();
        /* Load the custom degree-symbol character into LCD CGRAM */
        cust_lcd();
        /* Initialize I2C peripheral (used to talk to the AT24C256 EEPROM) */
        init_i2c();
        /* Attach and enable the UART0 receive interrupt (captures ESP01 responses) */
        init_inter();
        /* Configure keypad row pins as outputs */
        init_keypad();
        /* Configure the MQ-2 gas sensor digital-output pin as GPIO input */
        init_mq2();
/* Set initial RTC values */
       /* Write the (uninitialized/default) sec, min, hour values into the RTC time registers */
       set_time_info(&sec, &min, &hour);
       /* Write the (uninitialized/default) date, month, year values into the RTC date registers */
       set_date_info(&date, &month, &year);
       /* Write the (uninitialized/default) weekday value into the RTC day register */
       set_week(&week);
/* Read stored setpoint from EEPROM */
   	   /* Initialize the temperature setpoint to its default value (32 deg C) */
   	   set_point=32;
       /* Clear the LCD display before entering the main loop */
       cmd_lcd(0x01);
/* Initial ADC reading */
        /* Take one temperature sample so a valid reading exists before the loop starts */
        read_adc(1, &adc_value, &temperature); //F1
        /* Clear the LCD again after the initial reading */
        cmd_lcd(0x01);
        /* Brief pause after clearing the LCD */
        delay_ms(5);
/*Connecting to the ESP01*/
        /* Show "Connecting" status message on line 1 of the LCD */
        string_lcd("Connecting");
		/* Pause so the message is readable */
		delay_ms(500);
        /* Move cursor to line 2 of the LCD */
        cmd_lcd(0xC0);
        /* Show "To ESP01" status message on line 2 of the LCD */
        string_lcd("To ESP01");
		/* Pause so the message is readable */
		delay_ms(500);
/* Initialize ESP01 */
        /* Run the ESP01 AT-command handshake to join the configured Wi-Fi AP */
        init_esp01();
        /* Clear the LCD once Wi-Fi connection attempt completes */
        cmd_lcd(0x01);
        /* Brief pause after clearing the LCD */
        delay_ms(5);
/*while loop begins here*/
        /* ==================== Main monitoring loop (runs forever) ==================== */
        while(1)
        {
/* Read RTC values */
                /* Fetch the current time/date/weekday from the RTC peripheral */
                get_info(&sec, &min, &hour, &date, &month, &year, &week);
/* Display RTC info */
				/* Refresh the date/time shown on the LCD */
				display_info(sec, min, hour, date, month, year, week);
/* Read temperature */
                /* Sample the LM35 sensor to refresh the temperature reading */
                read_adc(1, &adc_value, &temperature);	
/* Display temperature */
                /* Refresh the temperature value shown on the LCD */
                temp_display(temperature);
/* Upload temperature for every 3 minutes */
          /* Elapsed-minutes check (wraps correctly across the top of the hour):
             true once at least TIME (3) minutes have passed since the last upload */
          if((((min - last_minute + 60) % 60) >= (unsigned int)TIME))
	    	{
                  /* Remember this minute as the last upload time */
                  last_minute = min;
				  /* Clear the LCD before showing the upload status message */
				  cmd_lcd(0x01);
                  /* Brief pause after clearing the LCD */
                  delay_ms(5);
				  /* Push the current temperature (x100, to preserve 2 decimal digits) to ThingSpeak field 1 */
				  update_data(1, (temperature * 100));
            }
/* Interrupt switch pressed */
			/* Settings button was pressed (flag set inside the EINT0 ISR) */
			if(interrupt_flag == 1)
			{
                  /* Clear the flag now that it is being serviced */
                  interrupt_flag = 0;
				  /* Remember current minute before entering the menu, to detect later if time changed */
				  minute_backup = min;
				  /* Open the keypad-driven settings menu (blocks until user exits) */
				  menu(&set_point,&sec,&min,&hour,&date,&month,&year,&week);
				  /* Clear the LCD after returning from the menu */
				  cmd_lcd(0x01);
                  /* Brief pause after clearing the LCD */
                  delay_ms(5);
			      /* If the minute changed while the menu was open, resync the upload timer */
			      if(minute_backup != min)
                        {
                                last_minute = min;
                        }
             } 
/* Temperature threshold condition :
if Temperature value exits more than set point then the buzzer should on 
otherwise it should off  */																 
			/* Compare the latest temperature reading against the configured setpoint */
			if(temperature>set_point)
			{
			      /* Turn the temperature buzzer ON */
			      IOSET0 = (1 << TEMP_BUZZER);
    		       /* Report the threshold-exceeding temperature to ThingSpeak field 2 */
    		       update_data(2, (temperature * 100));
			
            }
            else
            {
                   /* Temperature is within range: turn the temperature buzzer OFF */
                   IOCLR0 = (1 << TEMP_BUZZER);
            }
/* Smoke display */
                /* Move cursor and print the "G:" gas-status label on the LCD */
                cmd_lcd(0xC8);
                string_lcd(" G:");
//SETTING PO.29 HAS SMOKE DIGITAL OUTPUT PIN
				/* Read the MQ-2 digital output pin (P0.29): 0 = gas detected, 1 = clear */
				smoke_state = ((IOPIN0 >> 29) & 1);
/* Smoke released :
This function is used to represents wheather the gas is released or not*/
                /* Edge detected: gas was present before, now clear -> report "cleared" event */
                if((smoke_state == 1) && (previous_smoke == 0))
                {
                        /* Show '0' (clear) as the gas-status digit on the LCD */
                        data_lcd('0');
						/* Clear the LCD before showing the "Gas Cleared" message */
						cmd_lcd(0x01);
                        /* Brief pause after clearing the LCD */
                        delay_ms(5);
                        /* Move cursor to line 2 of the LCD */
                        cmd_lcd(0xC0);
                        /* Show "Gas Cleared" message */
                        string_lcd("Gas Cleared");
						/* Pause so the message is readable */
						delay_ms(1000);
						/* Clear the LCD before resuming normal display */
						cmd_lcd(0x01);
						/* Report the cleared gas state (value 0) to ThingSpeak field 3 */
						update_data(3,0);
                }		 
/* Smoke detected :
This function is used to represents wheather the gasis released or not*/
                /* Edge detected: gas was clear before, now present -> report "alert" event */
                if((smoke_state == 0) && (previous_smoke == 1))
                {
                        /* Show '1' (alert) as the gas-status digit on the LCD */
                        data_lcd('1');
						/* Clear the LCD before showing the "Gas alert" message */
						cmd_lcd(0x01);
                        /* Brief pause after clearing the LCD */
                        delay_ms(5);
                        /* Move cursor to line 2 of the LCD */
                        cmd_lcd(0xC0);
                        /* Show "Gas alert" message */
                        string_lcd("Gas alert");
						/* Pause so the message is readable */
						delay_ms(1000);
						/* Clear the LCD before resuming normal display */
						cmd_lcd(0x01);
						/* Report the gas-alert state (value 1) to ThingSpeak field 3 */
						update_data(3,1);
                }
/* Smoke buzzer control :
If the smoke released then the smoke buzzer will turn on
otherwise it should be in off state*/
                /* While gas/smoke is currently detected, drive the gas buzzer ON */
                if(smoke_state == 0)
                {
                        /* Gas buzzer ON */
                        IOSET1 = (1 << GAS_BUZZER);
						/* Mirror gas-detected state ('1') on the LCD */
						data_lcd('1');
                }
                else
                {
                        /* Gas buzzer OFF */
                        IOCLR1 = (1 << GAS_BUZZER);
						/* Mirror gas-clear state ('0') on the LCD */
						data_lcd('0');
                }
                /* Save current smoke state for edge detection on the next loop pass */
                previous_smoke = smoke_state;
        }	  
}
/* MAIN  function ends here	 */

/* --------------------------------------------------------------------------
 * EINT0 external interrupt service routine.
 * Fires when the settings/config push-button is pressed. Kept short:
 * it only raises a flag; the actual menu handling happens in the main
 * loop (interrupt_flag == 1 branch) so the ISR itself stays fast.
 * -------------------------------------------------------------------------- */
/* External interrupt service routine */
void sw_pressed(void) __irq
{
        /* Signal the main loop that the settings menu should be opened */
        interrupt_flag = 1;

        /* Clear interrupt flag */
        EXTINT = (1 << 0);

        /* End of interrupt */
        VICVectAddr = 0;
}