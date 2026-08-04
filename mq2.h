/* ==========================================================================
 * File   : mq2.h
 * Purpose: Public interface for the MQ-2 gas/smoke sensor driver.
 * ========================================================================== */
#include<lpc22xx.h>

/* Initialize the MQ-2 sensor's digital output pin as GPIO input */
void init_mq2(void);