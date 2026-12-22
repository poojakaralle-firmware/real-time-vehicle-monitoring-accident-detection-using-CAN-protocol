#include<LPC21xx.h>
#include"delay.h"
#include"type.h"
#include"defines.h"
#include"i2c_defines.h"
#include"mma_7660.h"

// Function to initialize I2C communication
void i2c_init(void)
{
    // Configure P0.2 as SCL (Serial Clock)
    // Configure P0.3 as SDA (Serial Data)
    // Select I2C function using PINSEL0
    PINSEL0 |= (SCL_0_2 | SDA_0_3);

    // Configure I2C clock high time
    // Determines the HIGH period of SCL signal
    I2SCLH = DIVIDER;

    // Configure I2C clock low time
    // Determines the LOW period of SCL signal
    I2SCLL = DIVIDER;

    // Enable I2C peripheral by setting I2EN bit
    I2CONSET = 1 << I2EN_BIT;

    // MMA7660 initialization is performed separately
    // mma7660_init();
}


// Function to generate I2C START condition
void i2c_start(void)
{
    // Set START bit to generate START condition
    // SDA changes from HIGH to LOW while SCL is HIGH
    I2CONSET = 1 << STA_BIT;

    // Wait until SI (Serial Interrupt) flag becomes 1
    // Indicates completion of START condition
    while(READBIT(I2CONSET,SI_BIT)==0);

    // Clear START bit after START condition is generated
    I2CONCLR = 1 << STAC_BIT;
}


// Function to generate repeated START condition
// Used when another START condition is required
// without generating a STOP condition
void i2c_restart(void)
{
    // Set START bit to generate repeated START condition
    I2CONSET = 1 << STA_BIT;

    // Clear SI flag to continue I2C operation
    I2CONCLR = 1 << SIC_BIT;

    // Wait until SI flag becomes 1
    // Indicates repeated START condition is completed
    while(READBIT(I2CONSET , SI_BIT) == 0);

    // Clear START bit
    I2CONCLR = 1 << STAC_BIT;
}


// Function to generate I2C STOP condition
void i2c_stop(void)
{
    // Set STOP bit to generate STOP condition
    // SDA changes from LOW to HIGH while SCL is HIGH
    I2CONSET = 1 << STO_BIT;

    // Clear SI flag
    I2CONCLR = 1 << SIC_BIT;
}


// Function to transmit one byte of data through I2C
void i2c_write(u8 dat)
{
    // Load data into I2C Data Register
    I2DAT = dat;

    // Clear SI flag to start data transmission
    I2CONCLR = 1 << SIC_BIT;

    // Wait until SI flag becomes 1
    // Indicates completion of data transmission
    while(READBIT(I2CONSET,SI_BIT) == 0);
}


// Function to receive one byte without sending ACK
// NACK indicates that the master does not want
// to receive any more data
u8 i2c_nack(void)
{
    // Clear SI flag to start receiving data
    // AA bit is not set, so ACK is not generated
    I2CONCLR = 1 << SIC_BIT;

    // Wait until received data is available
    while(READBIT(I2CONSET ,SI_BIT) == 0);

    // Return received byte from I2C Data Register
    return I2DAT;
}


// Function to receive one byte and send ACK
// ACK indicates that the master is ready
// to receive the next data byte
u8 i2c_mack(void)
{
    // Set AA bit to enable acknowledgement
    I2CONSET = 1 << AA_BIT;

    // Clear SI flag to start receiving data
    I2CONCLR = 1 << SIC_BIT;

    // Wait until received data is available
    while(READBIT(I2CONSET,SI_BIT) == 0);

    // Clear AA bit after receiving data
    I2CONCLR = 1 << AAC_BIT;

    // Return received byte from I2C Data Register
    return I2DAT;
}
