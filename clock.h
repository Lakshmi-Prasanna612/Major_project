/* ==========================================================================
 * File   : clock.h
 * Purpose: System clock constants (crystal, CPU, and peripheral clock)
 *          shared across peripheral drivers (UART, I2C, RTC, etc.).
 * ========================================================================== */

/* Crystal oscillator frequency */
#define FOSC 12000000

/* CPU clock frequency */
#define CCLK (5*FOSC)

/* Peripheral clock frequency */
#define PCLK (CCLK/4)