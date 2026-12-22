#include <LPC21xx.h>
#include "delay.h"
#include "mma_7660.h"
#include "i2c.h"
#include "lcd.h"
#include "lcd_defines.h"

// Define LED connections
#define GLED 21       // Green LED connected to P0.21
#define RLED 22       // Red LED connected to P0.22

// Variables to store accelerometer readings
s8 x, y, z;


// Function to detect abnormal acceleration
// and activate the airbag indication
void airbag_trigger()
{
    // Configure green and red LED pins as output
    IODIR0 |= (1<<GLED) | (1<<RLED);

    // Read acceleration values from MMA7660
    // X-axis acceleration
    x = mma7660_get_x();

    // Y-axis acceleration
    y = mma7660_get_y();

    // Z-axis acceleration
    z = mma7660_get_z();

    /*
    // Optional: Display X, Y and Z acceleration values on LCD

    lcd_cmd(GOTO_LINE_1_POS_0);
    lcd_int(x);

    lcd_str("   ");

    lcd_cmd(GOTO_LINE_1_POS_0 + 4);
    lcd_int(y);

    lcd_str("   ");

    lcd_cmd(GOTO_LINE_1_POS_0 + 8);
    lcd_int(z);

    lcd_str("   ");
    */

    // Check whether acceleration on any axis
    // is less than or equal to -25 or greater than or equal to +25

    if(((x <= -25 || x >= 25) ||
        (y <= -25 || y >= 25) ||
        (z <= -25 || z >= 25)))
    {
        // Turn ON both LEDs (active-LOW LED configuration)
        IOCLR0 = 1<<GLED;
        IOCLR0 = 1<<RLED;

        // Display custom airbag symbol (character code 7)
        // at LCD second row, column 11
        lcd_cmd(GOTO_LINE_2_POS_0 + 10);
        lcd_char(7);

        // Keep the indication active for 800 milliseconds
        delay_ms(800);

        // Turn OFF both LEDs
        IOSET0 = 1<<GLED;
        IOSET0 = 1<<RLED;

        // Clear the airbag symbol and surrounding display area
        lcd_cmd(GOTO_LINE_2_POS_0 + 9);
        lcd_str("     ");

        // Optional: Display acceleration value
        // lcd_cmd(GOTO_LINE_2_POS_0 + 5);
        // lcd_int(x);
    }

    /*
    // Previous alternative logic for separate axis detection

    else if(y <= -25 || y >= 25)
    {
        IOSET1 = 1<<RLED;
        IOCLR1 = 1<<GLED;
    }
    else
    {
        IOCLR1 = (1<<GLED) | (1<<RLED);
    }
    */
}
