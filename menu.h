/* ==========================================================================
 * File   : menu.h
 * Purpose: Public interface for the keypad-driven settings menu used to
 *          edit RTC date/time and the temperature setpoint.
 * ========================================================================== */
#ifndef _MENU_H_
#define _MENU_H_
void menu(unsigned int*,int*,int*,int*,int*,int*,int*,int*);

/* Display and run the settings menu (RTC edit / setpoint edit / view) */
int ip_keypad(int,int);

/* Read a numeric value typed on the keypad, bounded conceptually by min/max */
#endif