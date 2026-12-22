#include<LPC21xx.h>
#include"delay.h"
#include"type.h"
#include"defines.h"
#include"lcd.h"
#include"lcd_defines.h"

void lcd_init(void)
{   //IODIR1|=(0xff << LCD_DATA);
        //IODIR0|=(1<<RS)|(1<<RW)|(1<<EN);
        //IODIR0|=(0xf << LCD_DATA_1)|(0xf << LCD_DATA_2)|(1<<RS)|(1<<RW)|(1<<EN);
  IODIR0|=(0xff << LCD_DATA)|(1<<RS)|(1<<RW)|(1<<EN);


        delay_ms(20);
        lcd_cmd(0x30);
        delay_ms(8);
        lcd_cmd(0x30);
        delay_ms(1);
        lcd_cmd(0x30);
        delay_ms(1);
        lcd_cmd(0x38);
        lcd_cmd(0x10);
        lcd_cmd(0x01);
        lcd_cmd(0x06);
        lcd_cmd(0x0c);
    lcd_cmd(GOTO_LINE_1_POS_0);
}

void lcd_disp(u8 val)
{
        IOCLR0=1<<RW;//Write operation sel
        WRITEBYTE(IOPIN0,LCD_DATA,val);
  //WRITENIBBLE(IOPIN0,LCD_DATA_1,val);
  //WRITENIBBLE(IOPIN0,LCD_DATA_2,val);

        IOSET0=1<<EN;
        delay_us(2);//min of 450 nsec
        IOCLR0=1<<EN;
        delay_ms(2);
}

void lcd_cmd(u8 cmd)
{
        IOCLR0=1<<RS;//IR sel
        lcd_disp(cmd);
}

void lcd_char(s8 dat)
{
        IOSET0=1<<RS;//DR sel
        lcd_disp(dat);
}

void lcd_str(s8 *ptr)
{
        while(*ptr)
        {
                lcd_char(*ptr++);
        }
}

void lcd_int(s32 num)
{
        s8 a[10],i=0;

        if(num==0)
                lcd_char(0+48);
        else
        {
                if(num<0)
                {
                        lcd_char('-');
                        num=-num;
                }
                while(num)
                {
                        a[i++]=num%10+48;//ASCII Val
                        num/=10;
                }
                --i;
                for(;i>=0;i--)
                        lcd_char(a[i]);

 }
}

void lcd_f32(f32 num, u32 nDP)
{
        s32 n,i;
        if(num < 0 )
        {
                lcd_char('-');
                num = -num;
        }

        n = num;
        lcd_int(n);
        lcd_char('.');

        for(i = 0;i <= nDP ; i++)
        {
                num = (num - n) * 10;

                n=num;

                lcd_char(n + 48);
        }

}

void WriteToCGRAM(void)
{

        s8 i;//a[]={0x00,0x1f,0x11,0x11,0x11,0x1f,0x00,0x00};


        s8      a[] = {0x10,0x1c,0x1E,0x1f,0x1E,0x1C,0x10,0x00};
                s8      b[] = {0x01,0x07,0x0f,0x1f,0x0f,0x07,0x01,0x00};
                s8      c[] = {0x00,0x04,0x0e,0x1f,0x0e,0x04,0x00,0x00};
                s8  d[] = {0x00,0x00,0x00,0x00,0x00,0x00,0x1f,0x00};
                s8      e[] = {0x00,0x00,0x00,0x00,0x1f,0x1f,0x1f,0x00};
                s8      f[] = {0x00,0x00,0x1f,0x1f,0x1f,0x1f,0x1f,0x00};
                s8      g[] = {0x1f,0x1f,0x1f,0x1f,0x1f,0x1f,0x1f,0x00};
                s8      h[] = {0x1f,0x11,0x11,0x11,0x11,0x11,0x1f,0x00};

        lcd_cmd(0x40);//Cur is placed at CGRAM loc

        for(i=0;i<8;i++)
   {
                lcd_char(a[i]);
        }
        for(i = 0 ; i < 8 ;i++)
        {
                lcd_char(b[i]);
        }
        for(i=0;i<8;i++)
   {
                lcd_char(c[i]);
        }
        for(i = 0 ; i < 8 ;i++)
        {
                lcd_char(d[i]);
        }
        for(i=0;i<8;i++)
   {
                lcd_char(e[i]);
        }
                for(i = 0 ; i < 8 ;i++)
        {
                lcd_char(f[i]);
        }
        for(i=0;i<8;i++)
   {
                lcd_char(g[i]);
        }
        for(i=0;i<8;i++)
   {
                lcd_char(h[i]);
        }


}



void lcd_hex(u8 data)
{
        u8 up , low;
        up = (data >> 4) & 0x0f;
        low = data & 0x0f;

        if(up < 10)
        lcd_disp(up + '0');
        else
        lcd_disp(up - 10 + 'A');

        if(low < 10)
        lcd_disp(low + '0');
        else
        lcd_disp(low - 10 + 'A');
}

void lcd_hex_data(u32 value)
{
        lcd_str("0x");
        lcd_hex((value >> 24) & 0xff);
        lcd_hex((value >> 16) & 0xff);
        lcd_hex((value >> 8) & 0xff);
        lcd_hex(value & 0xff);
}

