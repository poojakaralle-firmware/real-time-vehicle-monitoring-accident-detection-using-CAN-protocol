#include<LPC21XX.h>
#include"delay.h"
#include"can.h"
#include"can_defines.h"
#include"type.h"
#include"lcd.h"
#include"lcd_defines.h"
#include"indicator.h"
#include"i2c.h"
#include"mma_7660.h"

#define TX_LED 0             // GPIO P0.0 is used as transmission LED

// Function declarations
void left(void);             // Function to transmit LEFT indicator command
void right(void);            // Function to transmit RIGHT indicator command

CANF rxF;                    // Structure variable to receive CAN frame

// External variables declared in other source files
extern volatile u32 blink1, blink2, flg1=0, flg2=0, eint_flg1, eint_flg2;
//extern volatile u32 eint_flg1, eint_flg2;

u8 fuel, blocks, i;          // Variables for fuel percentage and LCD fuel bar
u32 a=1, b=1;                // Initialized variables

int main()
{
    // Initialize CAN1 module for CAN communication
    can1_init();

    // Initialize external interrupts for indicator switches
    ext_int_init();

    // Initialize I2C communication for MMA7660 accelerometer
    i2c_init();

    // Initialize LCD display
    lcd_init();

    // Initialize MMA7660 accelerometer sensor
    mma7660_init();

    // Write custom characters into LCD CGRAM
    // These characters are used for indicator and fuel display
    WriteToCGRAM();

    while(1)
    {
        // Display project name on first LCD line
        lcd_cmd(GOTO_LINE_1_POS_0);
        lcd_str("------MAIN NODE-----");

        // Display airbag status label on second LCD line
        lcd_cmd(GOTO_LINE_2_POS_0);
        lcd_str("AIR_BAG");

        // Display indicator label on third LCD line
        lcd_cmd(0xD4);
        lcd_str("INDICATOR:");

        // Display fuel label on fourth LCD line
        lcd_cmd(0x94);
        lcd_str("FUEL: ");

        // Continuously monitor accelerometer
        // If an accident condition is detected,
        // the airbag trigger function is executed
        airbag_trigger();

        // Check whether a CAN frame has been received
        if(can1_rx(&rxF))
        {
            // Check whether the received CAN frame ID is 2
            // ID 2 is assigned to the fuel monitoring node
            if(rxF.ID == 2)
            {
                // Check accident condition again
                airbag_trigger();

                // Extract fuel percentage from received CAN data
                fuel = rxF.DATA2;

                // Limit fuel percentage to maximum 100
                if(fuel > 100)
                    fuel = 100;

                // Set LCD cursor to fourth line
                lcd_cmd(0x94);
                lcd_str("FUEL: ");

                // Calculate number of fuel bar blocks
                // Each block represents 25% fuel
                blocks = fuel / 25;

                // Display four custom characters as fuel bar
                for(i=0; i<4; i++)
                {
                    // Display filled block if fuel level permits
                    if(i < blocks)
                        lcd_char(i+3);

                    // Otherwise display blank space
                    else
                        lcd_char(' ');
                }

                // Display numerical fuel percentage
                lcd_int(fuel);

                // Display percentage symbol
                lcd_char('%');
            }
        }

        // Small delay to control LCD updating
        delay_ms(200);

        // Check LEFT indicator switch status
        if(blink1)
        {
            // Check whether a new left-switch interrupt occurred
            if(eint_flg1 == 1)
            {
                // Send LEFT indicator command through CAN
                left();
            }

            // Clear left external interrupt flag
            eint_flg1 = 0;

            // Set left indicator active flag
            flg1 = 1;

            // Move LCD cursor to left indicator position
            lcd_cmd(0xDE);

            // Clear previous indicator character
            lcd_char(' ');

            // Delay to create blinking effect
            delay_ms(500);

            // Move cursor to left indicator position again
            lcd_cmd(0xDE);

            // Display custom LEFT indicator character
            lcd_char(1);
        }
        else
        {
            // If left indicator was previously active,
            // send command to switch it OFF
            if(flg1 == 1)
            {
                left();
            }

            // Clear left indicator active flag
            flg1 = 0;

            // Display default LEFT indicator character
            lcd_cmd(0xDE);
            lcd_char(1);
        }

        // Display custom center indicator character
        lcd_cmd(0xE0);
        lcd_char(2);

        // Check RIGHT indicator switch status
        if(blink2)
        {
            // Check whether a new right-switch interrupt occurred
            if(eint_flg2 == 1)
            {
                // Send RIGHT indicator command through CAN
                right();
            }

            // Clear right external interrupt flag
            eint_flg2 = 0;

            // Set right indicator active flag
            flg2 = 1;

            // Move LCD cursor to right indicator position
            lcd_cmd(0xE2);

            // Clear previous indicator character
            lcd_char(' ');

            // Delay to create blinking effect
            delay_ms(500);

            // Move cursor to right indicator position again
            lcd_cmd(0xE2);

            // Display custom RIGHT indicator character
            lcd_char(0);
        }
        else
        {
            // If right indicator was previously active,
            // send command to switch it OFF
            if(flg2 == 1)
            {
                right();
            }

            // Clear right indicator active flag
            flg2 = 0;

            // Display default RIGHT indicator character
            lcd_cmd(0xE2);
            lcd_char(0);
        }
    }
}


// Function to transmit LEFT indicator command
void left(void)
{
    CANF txF;                 // Local CAN transmit frame

    // Monitor accident condition before transmitting
    airbag_trigger();

    // Configure P0.0 as output for transmission LED
    IODIR0 |= 1 << TX_LED;

    // Set CAN message identifier
    // ID 1 is assigned to indicator control node
    txF.ID = 1;

    // RTR = 0 indicates a data frame
    txF.bfv.RTR = 0;

    // DATA1 = 0x01 represents LEFT indicator command
    txF.DATA1 = 0x01;

    // Set CAN data length to 2 bytes
    txF.bfv.DLC = 2;

    // Transmit LEFT indicator command through CAN1
    can1_tx(txF);

    // Toggle transmission LED to indicate transmission
    IOPIN0 ^= 1 << TX_LED;

    // Clear left indicator active flag
    flg1 = 0;
}


// Function to transmit RIGHT indicator command
void right(void)
{
    CANF txF;                 // Local CAN transmit frame

    // Monitor accident condition before transmitting
    airbag_trigger();

    // Configure P0.0 as output for transmission LED
    IODIR0 |= 1 << TX_LED;

    // Set CAN message identifier
    // ID 1 is assigned to indicator control node
    txF.ID = 1;

    // RTR = 0 indicates a data frame
    txF.bfv.RTR = 0;

    // DATA1 = 0x02 represents RIGHT indicator command
    txF.DATA1 = 0x02;

    // Set CAN data length to 2 bytes
    txF.bfv.DLC = 2;

    // Transmit RIGHT indicator command through CAN1
    can1_tx(txF);

    // Toggle transmission LED to indicate transmission
    IOPIN0 ^= 1 << TX_LED;

    // Clear right indicator active flag
    flg2 = 0;
}
