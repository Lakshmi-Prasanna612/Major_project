/* ==========================================================================
 * File   : smoke.c
 * Purpose: Initialization for the MQ-2 Gas/Smoke sensor digital output pin.
 *          The sensor's digital output (DO) pin is configured as a normal
 *          GPIO input pin on the LPC2148 so its state can be polled to
 *          detect gas/smoke leakage.
 * ========================================================================== */

#include "mq2.h"

/* --------------------------------------------------------------------------
 * Function to initialize the MQ-2 sensor pin
 * Configures P0.29 as GPIO (function select bits cleared) so it can be
 * read as the smoke/gas digital output pin.
 * -------------------------------------------------------------------------- */
void init_mq2()
{
        PINSEL1=PINSEL1&~(3<<(2*(29-16)));
}