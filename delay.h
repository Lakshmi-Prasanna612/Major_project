/* ==========================================================================
 * File   : delay.h
 * Purpose: Public interface for simple busy-wait delay functions
 *          (microsecond, millisecond, second).
 * ========================================================================== */

#include<lpc21xx.h>

/* Function declarations */

/* Microsecond delay function */
void delay_us(unsigned int );

/* Millisecond delay function */
void delay_ms(unsigned int );

/* Second delay function */
void delay_s(unsigned int );