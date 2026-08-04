/* ==========================================================================
 * File   : esp011.h
 * Purpose: Public interface for the ESP01 Wi-Fi module driver - AP
 *          connection and ThingSpeak cloud data upload functions.
 * ========================================================================== */

#ifndef _ESP01_H_

#define _ESP01_H_


//int init_esp01(void);

/* Send a value to a specific ThingSpeak field over the open TCP connection */

/* Initialize ESP01: connects to the configured Wi-Fi Access Point */
void esp01_sendToThingspeak(int field,char val);
/* Update/upload a data field to ThingSpeak (wraps esp01_sendToThingspeak) */
void init_esp01(void);
/* Run the AT-command sequence to join the configured Wi-Fi Access Point */
void update_data(int field,char val);
int esp01_connectAP(void);

#endif