#include<LPC21XX.h>
#include"delay.h"
#include"can.h"
//#include"can_defines.h"
#include"type.h"
#include"indicator.h"

// Enumeration to define three indicator operating modes
typedef enum
{
    MODE_OFF = 0,       // Both indicators OFF
    MODE_LEFT,          // LEFT indicator mode
    MODE_RIGHT          // RIGHT indicator mode
} LED_MODE;

// Variable to store the current indicator operating mode
// Initially, both indicators are OFF
LED_MODE current_mode = MODE_OFF;

// Define P0.18 as transmission indication LED
#define LED 18

// CAN receive frame structure variable
CANF rxF;

int main()
{
    // Configure P0.18 as output pin
    IODIR0 |= (1 << LED);

    // Initialize CAN1 peripheral
    // Used to receive indicator commands from MAIN NODE
    can1_init();

    while(1)
    {
        // Check whether a CAN message has been received
        if(can1_rx(&rxF))
        {
            // Toggle P0.18 LED whenever a CAN frame is received
            // Indicates CAN message reception
            IOPIN0 ^= 1 << LED;

            // Check whether the received CAN message ID is 1
            // ID 1 is assigned to indicator control
            if(rxF.ID == 1)
            {
                // Check whether the received command is 0x01
                // 0x01 represents LEFT indicator command
                if(rxF.DATA1 == 0x01)
                {
                    // If LEFT mode is already active,
                    // switch the indicator OFF
                    if(current_mode == MODE_LEFT)
                        current_mode = MODE_OFF;

                    // Otherwise activate LEFT indicator mode
                    else
                        current_mode = MODE_LEFT;
                }

                // Check whether the received command is 0x02
                // 0x02 represents RIGHT indicator command
                else if(rxF.DATA1 == 0x02)
                {
                    // If RIGHT mode is already active,
                    // switch the indicator OFF
                    if(current_mode == MODE_RIGHT)
                        current_mode = MODE_OFF;

                    // Otherwise activate RIGHT indicator mode
                    else
                        current_mode = MODE_RIGHT;
                }
            }
        }

        // Execute the function according to current indicator mode
        switch(current_mode)
        {
            // LEFT indicator mode
            case MODE_LEFT:
                // Perform LEFT indicator blinking sequence
                led_left_step();
                break;

            // RIGHT indicator mode
            case MODE_RIGHT:
                // Perform RIGHT indicator blinking sequence
                led_right_step();
                break;

            // Both indicators OFF mode
            case MODE_OFF:
                // Switch OFF all indicator LEDs
                led_off();
                break;
        }
    }
}
