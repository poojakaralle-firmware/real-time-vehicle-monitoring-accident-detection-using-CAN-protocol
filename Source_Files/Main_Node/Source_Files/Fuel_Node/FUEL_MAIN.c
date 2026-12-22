#include<LPC21XX.h>
#include"delay.h"
#include"can.h"
#include"can_defines.h"
#include"type.h"

//#include"lcd.h"
//#include"lcd_defines.h"
//#include"indicator.h"

#include"fuel.h"          // Header file containing ADC functions

#define TX_LED 0           // P0.0 is used as CAN transmission indication LED

u32 dVal;                  // Stores the digital ADC value
f32 eAr;                   // Stores the equivalent analog voltage
int percentage;            // Stores calculated fuel percentage

int main()
{
    CANF txF;              // CAN transmit frame structure variable

    // Configure P0.0 as output pin
    // Used to indicate CAN data transmission
    IODIR0 |= 1 << TX_LED;

    // Initialize CAN1 peripheral
    can1_init();

    // Initialize ADC peripheral
    adc_init();

    // Configure CAN message identifier
    // ID 2 is assigned to fuel monitoring node
    txF.ID = 2;

    // RTR = 0 indicates CAN Data Frame
    txF.bfv.RTR = 0;

    // DATA1 is not used in this application
    // txF.DATA1 = 0;

    // DATA2 will contain fuel percentage
    // txF.DATA2 = 0;

    // Configure CAN Data Length Code
    // DLC = 8 means 8 data bytes
    txF.bfv.DLC = 8;

    while(1)
    {
        // Read ADC channel 1
        // dVal stores digital ADC output
        // eAr stores equivalent analog voltage
        read_adc_value(1, &dVal, &eAr);

        // Convert ADC digital value into percentage
        // 10-bit ADC output range = 0 to 1023
        // 0 ADC value    = 0% fuel
        // 1023 ADC value = 100% fuel
        percentage = (dVal * 100) / 1023;

        // Optional fuel calibration logic
        // Used when ADC readings have a specific sensor range

        /*
        if(percentage <= 8)
        {
            // Set fuel percentage to zero
            txF.DATA2 = 0;
        }
        else if(percentage >= 58)
        {
            // Set fuel percentage to maximum
            txF.DATA2 = 100;
        }
        else
        {
            // Convert sensor reading into calibrated percentage
            percentage = (dVal - 8) * 100 / (58 - 8);
        }
        */

        // Store calculated fuel percentage in CAN data field
        txF.DATA2 = percentage;

        // Transmit fuel information through CAN1
        can1_tx(txF);

        // Toggle P0.0 LED to indicate transmission
        IOPIN0 ^= 1 << TX_LED;

        // Wait 300 milliseconds before next ADC reading
        // Controls fuel monitoring transmission interval
        delay_ms(300);
    }
}
