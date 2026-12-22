
#include<LPC21xx.h>
#include"delay.h"
#include"type.h"
#include"defines.h"
#include"lcd.h"
#include"lcd_defines.h"

// Function to initialize the LCD
void lcd_init(void)
{
    // Configure LCD data pins (8-bit mode) as output
    // Also configure RS, RW and EN control pins as outputs

    IODIR0 |= (0xff << LCD_DATA) | (1<<RS) | (1<<RW) | (1<<EN);

    // Wait for LCD power supply to stabilize
    delay_ms(20);

    // LCD initialization sequence
    // 0x30: Set LCD to 8-bit interface mode
    lcd_cmd(0x30);
    delay_ms(8);

    lcd_cmd(0x30);
    delay_ms(1);

    lcd_cmd(0x30);
    delay_ms(1);

    // 0x38: 8-bit mode, 2-line display, 5x8 font
    lcd_cmd(0x38);

    // 0x10: Move cursor to the left
    lcd_cmd(0x10);

    // 0x01: Clear the LCD display
    lcd_cmd(0x01);

    // 0x06: Increment cursor position after writing
    lcd_cmd(0x06);

    // 0x0C: Display ON, cursor OFF, blinking OFF
    lcd_cmd(0x0c);

    // Set cursor to first row, first column
    lcd_cmd(GOTO_LINE_1_POS_0);
}


// Function to send one byte to the LCD
void lcd_disp(u8 val)
{
    // Select write operation (RW = 0)
    IOCLR0 = 1<<RW;

    // Place 8-bit data/command on LCD data pins
    WRITEBYTE(IOPIN0,LCD_DATA,val);

    // Generate Enable pulse to latch the data
    IOSET0 = 1<<EN;       // EN = 1
    delay_us(2);          // Enable pulse width
    IOCLR0 = 1<<EN;       // EN = 0

    // Allow LCD time to process the command/data
    delay_ms(2);
}


// Function to send a command to the LCD
void lcd_cmd(u8 cmd)
{
    // RS = 0: Select instruction register
    IOCLR0 = 1<<RS;

    // Send command to LCD
    lcd_disp(cmd);
}


// Function to display one character on LCD
void lcd_char(s8 dat)
{
    // RS = 1: Select data register
    IOSET0 = 1<<RS;

    // Send character to LCD
    lcd_disp(dat);
}


// Function to display a string on LCD
void lcd_str(s8 *ptr)
{
    // Continue until NULL character '\0' is encountered
    while(*ptr)
    {
        // Display current character and move to next character
        lcd_char(*ptr++);
    }
}


// Function to display an integer number on LCD
void lcd_int(s32 num)
{
    s8 a[10],i=0;

    // Special case: number is zero
    if(num==0)
        lcd_char(0+48);      // ASCII value of '0'
    else
    {
        // Check whether number is negative
        if(num<0)
        {
            lcd_char('-');   // Display minus sign
            num=-num;        // Convert to positive value
        }

        // Extract digits one by one in reverse order
        while(num)
        {
            a[i++]=num%10+48; // Convert digit to ASCII
            num/=10;          // Remove last digit
        }

        // Start from the last stored digit
        --i;

        // Display digits in correct order
        for(;i>=0;i--)
            lcd_char(a[i]);
    }
}


// Function to display a floating-point number
// nDP specifies the number of decimal digits
void lcd_f32(f32 num, u32 nDP)
{
    s32 n,i;

    // Check for negative number
    if(num < 0)
    {
        lcd_char('-');
        num = -num;
    }

    // Extract integer portion
    n = num;

    // Display integer portion
    lcd_int(n);

    // Display decimal point
    lcd_char('.');

    // Extract and display decimal digits
    for(i = 0; i <= nDP ; i++)
    {
        // Remove integer portion and multiply by 10
        num = (num - n) * 10;

        // Extract next decimal digit
        n = num;

        // Convert digit to ASCII and display
        lcd_char(n + 48);
    }
}


// Function to create custom characters in LCD CGRAM
void WriteToCGRAM(void)
{
    s8 i;

    // Each custom character requires 8 bytes (8 rows)
    // LCD supports up to 8 custom characters at a time

    // Custom character 0
    s8 a[] = {0x10,0x1c,0x1E,0x1f,0x1E,0x1C,0x10,0x00};

    // Custom character 1
    s8 b[] = {0x01,0x07,0x0f,0x1f,0x0f,0x07,0x01,0x00};

    // Custom character 2
    s8 c[] = {0x00,0x04,0x0e,0x1f,0x0e,0x04,0x00,0x00};

    // Custom character 3
    s8 d[] = {0x00,0x00,0x00,0x00,0x00,0x00,0x1f,0x00};

    // Custom character 4
    s8 e[] = {0x00,0x00,0x00,0x00,0x1f,0x1f,0x1f,0x00};

    // Custom character 5
    s8 f[] = {0x00,0x00,0x1f,0x1f,0x1f,0x1f,0x1f,0x00};

    // Custom character 6
    s8 g[] = {0x1f,0x1f,0x1f,0x1f,0x1f,0x1f,0x1f,0x00};

    // Custom character 7
    s8 h[] = {0x1f,0x11,0x11,0x11,0x11,0x11,0x1f,0x00};

    // 0x40: Set CGRAM address to location 0
    // CGRAM stores custom character patterns
    lcd_cmd(0x40);

    // Write 8 rows of custom character 0
    for(i=0;i<8;i++)
        lcd_char(a[i]);

    // Write custom character 1
    for(i=0;i<8;i++)
        lcd_char(b[i]);

    // Write custom character 2
    for(i=0;i<8;i++)
        lcd_char(c[i]);

    // Write custom character 3
    for(i=0;i<8;i++)
        lcd_char(d[i]);

    // Write custom character 4
    for(i=0;i<8;i++)
        lcd_char(e[i]);

    // Write custom character 5
    for(i=0;i<8;i++)
        lcd_char(f[i]);

    // Write custom character 6
    for(i=0;i<8;i++)
        lcd_char(g[i]);

    // Write custom character 7
    for(i=0;i<8;i++)
        lcd_char(h[i]);
}


// Function to display an 8-bit hexadecimal value
void lcd_hex(u8 data)
{
    u8 up, low;

    // Extract upper 4 bits (upper nibble)
    up = (data >> 4) & 0x0f;

    // Extract lower 4 bits (lower nibble)
    low = data & 0x0f;

    // Convert upper nibble into ASCII hexadecimal character
    if(up < 10)
        lcd_disp(up + '0');
    else
        lcd_disp(up - 10 + 'A');

    // Convert lower nibble into ASCII hexadecimal character
    if(low < 10)
        lcd_disp(low + '0');
    else
        lcd_disp(low - 10 + 'A');
}


// Function to display a 32-bit hexadecimal value
void lcd_hex_data(u32 value)
{
    // Display hexadecimal prefix
    lcd_str("0x");

    // Extract and display each byte, starting from MSB
    lcd_hex((value >> 24) & 0xff);
    lcd_hex((value >> 16) & 0xff);
    lcd_hex((value >> 8) & 0xff);
    lcd_hex(value & 0xff);
}
