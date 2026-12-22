#include <LPC21xx.h>
#include "i2c.h"
#include "delay.h"
#include "mma_7660.h"


// Function to write one byte of data into an MMA7660 register
void mma7660_write(u8 reg, u8 data)
{
    // Generate I2C START condition
    i2c_start();

    // Send MMA7660 slave address in WRITE mode
    i2c_write(MMA7660_SA);

    // Send the register address where data must be written
    i2c_write(reg);

    // Send the actual data to the selected register
    i2c_write(data);

    // Generate I2C STOP condition to end communication
    i2c_stop();

    // Small delay to allow the device to complete the operation
    delay_ms(2);
}


// Function to read one byte from an MMA7660 register
u8 mma7660_read(u8 reg)
{
    u8 data;

    // Generate START condition
    i2c_start();

    // Send slave address in WRITE mode
    // Writing the register address requires write mode
    i2c_write(MMA7660_SA);

    // Select the register from which data must be read
    i2c_write(reg);

    // Generate repeated START condition
    // Bus communication continues without releasing the bus
    i2c_restart();

    // Send slave address in READ mode
    i2c_write(MMA7660_SA_R);

    // Read one byte from the sensor
    // NACK indicates that the master does not request another byte
    data = i2c_nack();

    // Generate STOP condition to end I2C communication
    i2c_stop();

    // Small delay
    delay_ms(2);

    // Return the received register value
    return data;
}


// Function to initialize the MMA7660 accelerometer
void mma7660_init(void)
{
    // Wait for sensor power-up
    delay_ms(10);

    // Put the accelerometer into standby mode
    // MODE register = 0x00
    mma7660_write(MMA_MODE, 0x00);

    delay_ms(10);

    // Configure sample rate
    // SR register = 0x00
    // According to the selected MMA7660 configuration,
    // this setting selects 120 samples per second
    mma7660_write(MMA_SR, 0x00);

    // Activate the accelerometer
    // MODE register = 0x01
    mma7660_write(MMA_MODE, 0x01);

    // Allow the sensor to start operating
    delay_ms(10);
}


// Function to convert raw 6-bit sensor data
// into a signed 8-bit value
s8 convert_data(u8 val)
{
    // Keep only the lower 6 bits
    val &= 0x3F;

    // Check bit 5, which is the sign bit
    if(val & 0x20)
    {
        // Extend the sign to the upper two bits
        // This converts the 6-bit two's-complement value
        // into an 8-bit signed value
        val |= 0xC0;
    }

    // Return signed acceleration value
    return (s8)val;
}


// Function to read X-axis acceleration
s8 mma7660_get_x(void)
{
    // Read XOUT register and convert raw data
    return convert_data(mma7660_read(MMA_XOUT));
}


// Function to read Y-axis acceleration
s8 mma7660_get_y(void)
{
    // Read YOUT register and convert raw data
    return convert_data(mma7660_read(MMA_YOUT));
}


// Function to read Z-axis acceleration
s8 mma7660_get_z(void)
{
    // Read ZOUT register and convert raw data
    return convert_data(mma7660_read(MMA_ZOUT));
}
