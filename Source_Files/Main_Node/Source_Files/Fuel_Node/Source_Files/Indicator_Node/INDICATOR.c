#include<LPC21XX.h>
#include"delay.h"
//#include"can.h"
//#include"can_defines.h"
#include"type.h"

// Starting GPIO pin number for LED connection
#define LED_START 0

// Create an 8-bit mask for LED pins P0.0 to P0.7
// 0xFF = 11111111 in binary
#define INDICATOR 0xFF << LED_START

// Static variable to maintain the current LED position
// Initial position is LED 0 (P0.0)
static s32 position = 0;

// Variable declaration
s32 i;


// Function to create LEFT running LED pattern
void led_left_step(void)
{
    // Configure P0.0 to P0.7 as output pins
    IODIR0 |= 0xFF << LED_START;

    // Turn OFF all eight indicator LEDs
    IOCLR0 = INDICATOR;

    // Turn ON the LED corresponding to current position
    // Example: position = 0 turns ON P0.0
    //          position = 1 turns ON P0.1
    IOSET0 = 1 << (LED_START + position);

    // Move to the next LED position
    position++;

    // After reaching LED 7, restart from LED 0
    if(position >= 8)
        position = 0;

    // Delay between LED movements
    // Creates running LED effect
    delay_ms(100);
}


// Function to create RIGHT running LED pattern
void led_right_step(void)
{
    // Configure P0.0 to P0.7 as output pins
    IODIR0 |= 0xFF << LED_START;

    // Turn OFF all eight indicator LEDs
    IOCLR0 = INDICATOR;

    // Turn ON the LED corresponding to current position
    IOSET0 = 1 << (LED_START + position);

    // Move to the previous LED position
    position--;

    // If position becomes negative,
    // restart from LED 7
    if(position < 0)
        position = 7;

    // Delay between LED movements
    // Creates running LED effect
    delay_ms(100);
}


// Function to turn OFF all indicator LEDs
void led_off(void)
{
    // Set P0.0 to P0.7 HIGH
    // LEDs are assumed to be active LOW
    IOSET0 = INDICATOR;
}
