/* ==========================================================================
 * File   : adc.h
 * Purpose: Channel/register bit definitions and public interface for
 *          the on-chip ADC driver (used to read the LM35 sensor).
 * ========================================================================== */

#include<lpc21xx.h>

/* ADC input channel numbers (AIN0-AIN7) */
#define  AIN0 0
#define  AIN1 1
#define  AIN2 2
#define  AIN3 3
#define  AIN4 4
#define  AIN5 5
#define  AIN6 6
#define  AIN7 7

/* Clock constants used to derive the ADC clock divider */
#define FOSC 12000000
#define CCLK (5*FOSC)
#define PCLK (CCLK/4)
#define ADC_CLK 3000000
/* Desired ADC sampling clock frequency */
#define CLK_DIV ((PCLK/ADC_CLK)-1)
/* ADCR clock-divider value computed from PCLK / ADC_CLK */
#define BURST 16
/* ADC burst mode bit width (not used directly, kept for reference) */
#define CLKDIV_POS 8
/* Bit position of the clock-divider field in ADCR */
#define PDN 21
/* Bit position of the power-down (PDN) control bit in ADCR */
#define START 24
/* Bit position of the START conversion field in ADCR */
#define RESULT 6
/* Bit position of the RESULT field in ADDR */
#define DONE 31
/* Bit position of the DONE flag in ADDR */
void init_adc(void);

/* Initialize the ADC peripheral */
void read_adc(int chno,int *dval,float *aval);
/* Read a channel: raw digital count (dval) and converted analog value (aval) */
void temp_display(float );
/* Display the current temperature value on the LCD */