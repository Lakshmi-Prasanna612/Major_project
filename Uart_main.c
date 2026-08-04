/* ==========================================================================
 * File   : Uart_main.c
 * Purpose: UART0 receive interrupt handler and interrupt initialization
 *          used to capture incoming characters (e.g. ESP01 responses)
 *          into a shared receive buffer "buff".
 * ========================================================================== */

#include<lpc21xx.h>
#include "uart.h"

/* Shared UART receive buffer defined in uart.c */
extern char buff[300];

/* store  -> holds IIR status when interrupt is not a "receive data" event
   ch     -> temporary variable to hold the last received byte */
char store,ch;

/* Shared receive buffer index defined in uart.c */
extern int i;

/* --------------------------------------------------------------------------
 * UART0 Receive Interrupt Service Routine
 * Triggered whenever UART0 raises an interrupt (RDA / CTI etc.)
 * -------------------------------------------------------------------------- */
void uart_rx(void) __irq
{
        /* Check if interrupt is due to "Receive Data Available" (RDA) */
        if(U0IIR&0X04)
        {
                /* Read received byte from UART receive buffer register */
                ch=U0RBR;

                /* Store byte into buffer if space is available */
                if(i<299)
                        buff[i++]=ch;
        }
        else
        {
                /* For any other interrupt source, just capture IIR status */
                store=U0IIR;
        }
                /* Acknowledge interrupt to VIC (end of ISR) */
                VICVectAddr=0;
}

/* --------------------------------------------------------------------------
 * Function to initialize UART0 receive interrupt on the VIC
 * -------------------------------------------------------------------------- */
void init_inter()
{
        VICIntSelect = 0x00000000; // IRQ
  VICVectAddr0 = (unsigned)uart_rx;
  VICVectCntl0 = 0x20 | 6; /* UART0 Interrupt */
  VICIntEnable = 1 << 6;   /* Enable UART0 Interrupt */
  U0IER = 0x03;
}