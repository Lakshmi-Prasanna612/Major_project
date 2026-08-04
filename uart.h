/* ==========================================================================
 * File   : uart.h
 * Purpose: Public interface for the UART0 driver - initialization,
 *          character/string/number transmission, reception, and the
 *          receive interrupt handler used to capture ESP01 responses.
 * ========================================================================== */

#include "clock.h"

/* Set to 1 to enable UART0 receive-interrupt support in init_uart() */
#define UART_INT_ENABLE 1

/* UART0 receive interrupt service routine (declared __irq) */
void UART0_isr(void) __irq;
/* Function declarations */

/* Initialize UART peripheral */
void init_uart(void);

/* Transmit single character through UART */
void tx_uart(char ch);

/* Receive single character from UART */
char rx_uart(void);

/* Transmit string through UART */
void string_uart(char *);

/* Transmit integer value through UART */
void int_uart(unsigned int);

/* Transmit floating point value through UART */
void float_uart(float);

/* Display time through UART */
void disp_time(int h,int m,int s);

/* Initialize UART interrupt */
void init_inter(void);