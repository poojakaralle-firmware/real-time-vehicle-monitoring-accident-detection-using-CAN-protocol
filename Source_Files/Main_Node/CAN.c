#include<LPC21XX.h>
#include"type.h"
#include"delay.h"
#include"can_defines.h"
#include"can.h"

// Function to initialize CAN1 peripheral
void can1_init(void)
{
    // Configure P0.25 as CAN1 receiver (RD1)
    // PINSEL1 bits 19:18 = 01
    // First clear both function-selection bits
    // Then set bit 18 to select CAN1 RD1 function
    // PINSEL1 |= (RD1_PIN_0_25);
    PINSEL1 = (PINSEL1 & ~(3U << 18)) | (1U << 18);

    // Set CAN1 into Reset Mode
    // RM_BIT represents the Reset Mode bit in C1MOD
    // Configuration of CAN registers is performed in Reset Mode
    C1MOD |= 1 << RM_BIT;

    // Disable acceptance filtering
    // ACCOFF = 0 means acceptance filtering is enabled
    // ACCOFF = 1 means acceptance filtering is disabled
    AFMR &= ~(1 << ACCOFF_BIT);

    // Enable Acceptance Filter Bypass mode
    // Allows CAN messages to bypass the acceptance filter
    AFMR |= 1 << ACCBP_BIT;

    // Configure CAN1 baud rate and timing parameters
    // BTR_LVAL contains the required CAN bit timing configuration
    C1BTR = BTR_LVAL;

    // Clear Reset Mode bit
    // CAN1 starts normal operation
    C1MOD &= ~(1 << RM_BIT);
}


// Function to transmit CAN message through CAN1
void can1_tx(CANF txF)
{
    // Initialize timeout counter
    // Prevents waiting indefinitely for transmission completion
    u32 timeout = 50000;

    // Check whether CAN Transmit Buffer 1 is available
    // TBS1 = 1 indicates transmit buffer 1 is available
    while(((C1GSR >> TBS1_BIT) & 1) == 0);

    // Load CAN message identifier into transmit ID register
    C1TID1 = txF.ID;

    // Configure CAN Transmit Frame Information register
    // RTR specifies Data Frame or Remote Frame
    // DLC specifies the number of data bytes
    C1TFI1 = ((txF.bfv.RTR << RTR_BIT) |
              (txF.bfv.DLC << DLC_BIT));

    // Check whether the frame is a Data Frame
    // RTR = 0 means Data Frame
    // RTR = 1 means Remote Frame
    if(txF.bfv.RTR != 1)
    {
        // Load first 4 bytes of CAN data into transmit register
        C1TDA1 = txF.DATA1;

        // Load next 4 bytes of CAN data into transmit register
        C1TDB1 = txF.DATA2;
    }

    // Request CAN transmission
    // STB1 selects Transmit Buffer 1
    // TR initiates transmission
    C1CMR |= ((1 << STB1_BIT) | (1 << TR_BIT));

    // Wait until transmission is completed
    // TCS1 = 1 indicates successful transmission completion
    while(((C1GSR >> TCS1_BIT) & 1) == 0)
    {
        // Decrease timeout counter
        // Exit loop if timeout reaches zero
        if(timeout-- == 0)
            break;
    }
}


// Function to receive CAN message through CAN1
// Pointer is used to store received data in the caller's structure
u8 can1_rx(CANF *rxF)
{
    // Check whether a CAN message is available in receive buffer
    // RBS = 1 indicates that a message is available
    // RBS = 0 means no message is available

    //while(((C1GSR >> RBS_BIT) & 1) == 0);

    // Non-blocking reception:
    // Return 0 immediately if no CAN message is available
    if(((C1GSR >> RBS_BIT) & 1) == 0)
    {
        return 0;
    }

    // Read received CAN message identifier
    rxF->ID = C1RID;

    // Extract RTR bit from Receive Frame Status register
    // RTR = 0 means Data Frame
    // RTR = 1 means Remote Frame
    rxF->bfv.RTR = ((C1RFS >> RTR_BIT) & 1);

    // Extract DLC field from Receive Frame Status register
    // DLC indicates the number of data bytes received
    rxF->bfv.DLC = ((C1RFS >> DLC_BIT) & 15);

    // Check whether received frame is a Data Frame
    if(rxF->bfv.RTR == 0)
    {
        // Read first 4 bytes of received CAN data
        rxF->DATA1 = C1RDA;

        // Read next 4 bytes of received CAN data
        rxF->DATA2 = C1RDB;
    }

    // Release Receive Buffer
    // RRB = 1 indicates that the received message has been read
    // CAN controller can accept the next received message
    C1CMR |= (1 << RRB_BIT);

    // Return 1 to indicate successful reception
    return 1;
}
