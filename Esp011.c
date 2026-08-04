/* ==========================================================================
 * File   : Esp011.c
 * Purpose: Driver for the ESP01 Wi-Fi module. Handles connecting the
 *          module to a Wi-Fi Access Point using AT commands, and sending
 *          sensor field data (temperature / setpoint / smoke) to the
 *          ThingSpeak cloud platform over a TCP connection.
 *          Status messages are shown on the LCD at each step.
 * ========================================================================== */

//
#include <string.h>
#include "uart.h"
#include "delay.h"
#include "lcd_defines.h"
#include"esp011.h"
extern char buff[200];
extern unsigned char i;
int time=0;
/* --------------------------------------------------------------------------
 * Function to initialize the ESP01 module by connecting it to the
 * configured Wi-Fi Access Point.
 * -------------------------------------------------------------------------- */
void init_esp01(void)
{
esp01_connectAP();
}

/* --------------------------------------------------------------------------
 * Function to update/upload a data field to ThingSpeak cloud.
 * field -> ThingSpeak field number (1=temperature, 2=setpoint, 3=smoke)
 * val   -> value to be sent for that field
 * -------------------------------------------------------------------------- */
void update_data(int field,char val)
{
	esp01_sendToThingspeak(field,val);
} 

/* --------------------------------------------------------------------------
 * Function to connect ESP01 to the Access Point.
 * Performs the AT command handshake sequence step by step:
 *   1. "AT"          -> check module is responding
 *   2. "ATE0"        -> disable command echo
 *   3. "AT+CIPMUX"   -> set single connection mode
 *   4. "AT+CWQAP"    -> disconnect from any previous AP
 *   5. "AT+CWJAP"    -> join the configured Wi-Fi network
 * At each step the module's response is checked for "OK"/expected
 * keyword and status is displayed on the LCD.
 * -------------------------------------------------------------------------- */
int esp01_connectAP()
{
	/* Step 1: Send "AT" to verify the module is responding */
	cmd_lcd(0x01);
	cmd_lcd(0x80);
	string_lcd("AT");
	delay_ms(1000);
	string_uart("AT\r\n");
	i=0;memset(buff,'\0',200);
	/* Wait for response bytes to arrive in buff (with timeout) */
	while((i<4)&&(time<200))
	{
	delay_ms(10);
	time++;
	}
	if(time>=200)
	{
	return -1;
	}
	delay_ms(100);
    buff[i] = '\0';
	cmd_lcd(0x01);
	cmd_lcd(0x80);
	delay_ms(100);
   /* Check whether module replied with "OK" */
   if(strstr(buff,"OK"))
	{   cmd_lcd(0x01);
		cmd_lcd(0x80);
		string_lcd("OK");
		delay_ms(1000);		
	}

	else

	{
			 	cmd_lcd(0x01);

		cmd_lcd(0x80);

		string_lcd("ERROR");

		delay_ms(1000);		

	//	return;

	}

	

	


	/* Step 2: Send "ATE0" to disable command echo from the module */
	cmd_lcd(0x01);

	cmd_lcd(0x80);

	string_lcd("ATE0");

	delay_ms(1000);

	string_uart("ATE0\r\n");

	i=0;memset(buff,'\0',200);

//	while(i<4);
while((i<4)&&(time<200))
	{
	delay_ms(10);
	time++;
	}
	if(time>=200)
	{
	return -1;
	}

	delay_ms(500);

	buff[i] = '\0';

	cmd_lcd(0x01);

	cmd_lcd(0x80);
	 

	//string_lcd(buff);

	delay_ms(500);

	if(strstr(buff,"OK"))

	{
		   	cmd_lcd(0x01);
		cmd_lcd(0x80);

		string_lcd("OK");

		delay_ms(1000);		

	}

	else

	{
				cmd_lcd(0x01);
		cmd_lcd(0x80);

		string_lcd("ERROR");

		delay_ms(1000);		

	//	return;

	}


	/* Step 3: Send "AT+CIPMUX=0" to set single TCP connection mode */
	cmd_lcd(0x01);

	cmd_lcd(0x80);

	string_lcd("AT+CIPMUX");

	delay_ms(1000);

	string_uart("AT+CIPMUX=0\r\n");

	i=0;memset(buff,'\0',200);

	//while(i<4);
	while((i<4)&&(time<200))
	{
	delay_ms(10);
	time++;
	}
	if(time>=200)
	{
	return -1;
	}

	delay_ms(500);

	buff[i] = '\0';

	cmd_lcd(0x01);

	cmd_lcd(0x80);
	 //memset(buff,'\0',200);//line

	//string_lcd(buff);

	delay_ms(500);

	if(strstr(buff,"OK"))

	{
							  	cmd_lcd(0x01);
		cmd_lcd(0x80);

		string_lcd("OK");

		delay_ms(1000);		

	}

	else

	{

											  							  	cmd_lcd(0x01);

		cmd_lcd(0x80);

		string_lcd("ERROR");

		delay_ms(1000);		

//		return;

	}

	


	/* Step 4: Send "AT+CWQAP" to disconnect from any existing Access Point */
	cmd_lcd(0x01);

	cmd_lcd(0x80);

	string_lcd("AT+CWQAP");

	delay_ms(1000);

	string_uart("AT+CWQAP\r\n");

	i=0;memset(buff,'\0',200);

//	while(i<4);
while((i<4)&&(time<200))
	{
	delay_ms(10);
	time++;
	}
	if(time>=200)
	{
	return -1;
	}

	delay_ms(1500);

	buff[i] = '\0';

	cmd_lcd(0x01);

	cmd_lcd(0x80);

	//string_lcd(buff);

	delay_ms(500);

	if(strstr(buff,"OK"))

	{
		cmd_lcd(0x01);

		cmd_lcd(0x80);

		string_lcd("OK");

		delay_ms(1000);		

	}

	else

	{

							  	cmd_lcd(0x01);
		cmd_lcd(0x80);

		string_lcd("ERROR");

		delay_ms(1000);		

//		return;

	}
	/* Step 5: Send "AT+CWJAP" with SSID/password to join the Wi-Fi network */
	cmd_lcd(0x01);

	cmd_lcd(0x80);

	string_lcd("AT+CWJAP");
	delay_ms(1000);
	string_uart("AT+CWJAP=\"iotserver\",\"iotserver123\"\r\n");
	i=0;memset(buff,'\0',200);

//	while(i<4);
while((i<4)&&(time<200))
	{
	delay_ms(10);
	time++;
	}
	if(time>=200)
	{
	return -1;
	}

	delay_ms(2500);

	buff[i] = '\0';

	cmd_lcd(0x01);

	cmd_lcd(0x80);

	//string_lcd(buff);

	delay_ms(500);

	if(strstr(buff,"WIFI CONNECTED"))

	{
		cmd_lcd(0x01);

		cmd_lcd(0x80);

		string_lcd("OK");

		delay_ms(1000);		

	}

	else

	{
		cmd_lcd(0x01);

		cmd_lcd(0x80);

		string_lcd("ERROR");

		delay_ms(1000);		

		//return;

	}
	return 1;
}



/* --------------------------------------------------------------------------
 * Function to open a TCP connection to ThingSpeak and upload the given
 * field value using the ThingSpeak HTTP GET update API.
 * field -> ThingSpeak field number to update
 * val   -> value to send for that field
 * -------------------------------------------------------------------------- */
void esp01_sendToThingspeak(int field,char val)

{

	/* Open TCP connection to ThingSpeak server on port 80 */
	cmd_lcd(0x01);

	cmd_lcd(0x80);

	string_lcd("AT+CIPSTART");

	delay_ms(1000);


	string_uart("AT+CIPSTART=\"TCP\",\"api.thingspeak.com\",80\r\n");

	i=0;memset(buff,'\0',200);

	while(i<5);

	delay_ms(2500);

	buff[i] = '\0';

	cmd_lcd(0x01);

	cmd_lcd(0x80);

//	string_lcd(buff);

	delay_ms(500);

/* Proceed only if TCP connection was established successfully */
if(strstr(buff,"CONNECT") || strstr(buff,"ALREADY CONNECTED"))

{
		cmd_lcd(0x01);

		cmd_lcd(0x80);

		string_lcd("OK");

		delay_ms(1000);

		

		cmd_lcd(0x01);

		cmd_lcd(0x80);

		string_lcd("AT+CIPSEND");

		delay_ms(1000);

		string_uart("AT+CIPSEND=48\r\n");

		i=0;memset(buff,'\0',200);
		delay_ms(500);
		/* Select which ThingSpeak field to update based on sensor type */
		if(field==1)
		{
			string_uart("GET /update?api_key=Q43AYRYENWQO5RE1&field1=");
			cmd_lcd(0x01);
			cmd_lcd(0x80);
			string_lcd("uploading temp..");
		}

		else if(field==2)
		{
	string_uart("GET /update?api_key=Q43AYRYENWQO5RE1&field2=");//LUCKY API KEY
		cmd_lcd(0x01);
	
               cmd_lcd(0x80);
            string_lcd("uploading FILED2");
			cmd_lcd(0xc0);
			string_lcd("setpoint..");
			//return;

		}

		else if(field==3)
		{
	string_uart("GET /update?api_key=Q43AYRYENWQO5RE1&field3=");
				  	  cmd_lcd(0x01);
             cmd_lcd(0x80);
              string_lcd("uploading smoke..");

		}

		 // string_lcd("val");
		  delay_ms(200);
		int_uart(val);

		string_uart("\r\n");
		delay_ms(100);
		string_uart("AT+CIPCLOSE\r\n");
		delay_ms(1000);
		
		buff[i] = '\0';

		cmd_lcd(0x01);
		/* Check ThingSpeak server response to confirm data was updated */
		if(strstr(buff,"OK"))

		{

			cmd_lcd(0x01);

			cmd_lcd(0x80);//line
			string_lcd("DATA UPDATED");
			

			delay_ms(1000);	
			cmd_lcd(0x01);		

		}


		else

		{

			cmd_lcd(0x01);
			cmd_lcd(0x80);

			string_lcd("DATA NOT UPDATED");

			delay_ms(1000);	

		}

		

}

/* TCP connection to ThingSpeak failed */
else

{

		cmd_lcd(0x01);
		cmd_lcd(0x80);

		string_lcd("ERROR");

		delay_ms(1000);		

		return;

}

}