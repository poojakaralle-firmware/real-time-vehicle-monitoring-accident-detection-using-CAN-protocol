#include<LPC21XX.h>
#include"delay.h"
#include"can.h"
#include"can_defines.h"
#include"type.h"
#include"lcd.h"
#include"lcd_defines.h"
#include"indicator.h"

#define TX_LED 0             // P0.0 used as transmission indication LED


// Global interrupt flags
// volatile is used because these variables are modified inside ISRs
volatile u32 blink1 = 0, blink2 = 0;
volatile u32 eint_flg1 = 0, eint_flg2 = 0;


// External Interrupt 0 Service Routine
// Executed when an interrupt occurs on EINT0 (P0.1)
void eint0_isr(void) __irq
{
    // Previously, CAN transmission was performed directly inside ISR.
    // It is commented because the main program handles CAN transmission.

    /*
    CANF txF;
    airbag_trigger();
    IODIR0 |= 1 << TX_LED;

    txF.ID = 1;
    txF.bfv.RTR = 0;
    txF.DATA1 = 0x01;
    txF.bfv.DLC = 2;

    can1_tx(txF);
    IOPIN0 ^= 1 << TX_LED;
    */

    // Toggle LEFT indicator status
    // If blink1 = 0, it becomes 1
    // If blink1 = 1, it becomes 0
    blink1 = !blink1;

    // Disable RIGHT indicator when LEFT is selected
    blink2 = 0;

    // Set flag to indicate EINT0 interrupt occurred
    // Main program checks this flag and sends CAN command
    eint_flg1 = 1;

    // Clear EINT0 interrupt flag
    // Acknowledges the external interrupt
    EXTINT = 1 << 0;

    // Inform VIC that interrupt servicing is completed
    VICVectAddr = 0;
}


// External Interrupt 2 Service Routine
// Executed when an interrupt occurs on EINT2 (P0.7)
void eint2_isr(void) __irq
{
    // Previously, CAN transmission was performed directly inside ISR.
    // It is commented because the main program handles CAN transmission.

    /*
    CANF txF;
    airbag_trigger();

    IODIR0 |= 1 << TX_LED;

    txF.ID = 1;
    txF.bfv.RTR = 0;
    txF.DATA1 = 0x02;
    txF.bfv.DLC = 2;

    can1_tx(txF);
    IOPIN0 ^= 1 << TX_LED;
    */

    // Toggle RIGHT indicator status
    blink2 = !blink2;

    // Disable LEFT indicator when RIGHT is selected
    blink1 = 0;

    // Set flag to indicate EINT2 interrupt occurred
    // Main program checks this flag and sends CAN command
    eint_flg2 = 1;

    // Clear EINT2 interrupt flag
    EXTINT = 1 << 2;

    // Inform VIC that interrupt servicing is completed
    VICVectAddr = 0;
}


// Function to initialize external interrupts
void ext_int_init(void)
{
    // Configure P0.1 as EINT0
    // Configure P0.7 as EINT2
    PINSEL0 |= EINT0_0_1 |
               EINT2_0_7;

    // Enable EINT0 and EINT2 interrupt channels in VIC
    VICIntEnable = (1 << EINT0_VIC_CHNO) |
                   (1 << EINT2_VIC_CHNO);

    // Configure VIC vector slot 0 for EINT0
    // Bit 5 enables the vector slot
    // Remaining bits specify the interrupt channel number
    VICVectCntl0 = (1 << 5) | EINT0_VIC_CHNO;

    // Assign EINT0 ISR address to VIC vector slot 0
    VICVectAddr0 = (s32)eint0_isr;

    // Configure VIC vector slot 1 for EINT2
    VICVectCntl1 = (1 << 5) | EINT2_VIC_CHNO;

    // Assign EINT2 ISR address to VIC vector slot 1
    VICVectAddr1 = (s32)eint2_isr;

    // Configure EINT0 and EINT2 as edge-triggered interrupts
    // EXTMODE bit 0 = 1 selects edge-triggered EINT0
    // EXTMODE bit 2 = 1 selects edge-triggered EINT2
    EXTMODE = (1 << 0) |
              (1 << 2);

    // EXTPOLAR is not modified here.
    // Default polarity is falling edge (active LOW).

    // Configure external interrupt status LEDs if required
}
