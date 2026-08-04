/* ==========================================================================
 * File   : lcd_display.h
 * Purpose: Public interface for the LCD settings-menu module
 *          (menu navigation and generic keypad numeric input).
 * ========================================================================== */

/* Function to display editing menu */
void menu(char *,
          int *,
          int *,
          int *,
          int *,
          int *,
          int *,
          int *);

/* Function to read value from keypad */
int ip_keypad(void);