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

#define TX_LED 0

void left(void);
void right(void);


CANF rxF;
extern volatile u32 blink1 ,blink2,flg1 = 0,flg2 = 0,eint_flg1,eint_flg2;
u8 fuel,blocks,i;
u32 a=1,b=1;

int main()
{
  can1_init();
  ext_int_init();
  i2c_init();
  lcd_init();
  //lcd_str("---MAJOR  PROJECT---");

  mma7660_init();
  WriteToCGRAM();

        while(1)
        {       lcd_cmd(GOTO_LINE_1_POS_0);
                lcd_str("------MAIN NODE-----");
                lcd_cmd(GOTO_LINE_2_POS_0);
                lcd_str("AIR_BAG");
                lcd_cmd(0xD4);
                lcd_str("INDICATOR:");
                lcd_cmd(0x94);
                lcd_str("FUEL: ");

                airbag_trigger();

                if(can1_rx(&rxF))
                                {
                                        if(rxF.ID == 2)
                                        {
                                                airbag_trigger();
                                                fuel = rxF.DATA2;

                                                if(fuel > 100)
                                                                fuel=100;

                                                lcd_cmd(0x94);
                                                lcd_str("FUEL: ");

                                                blocks=fuel/25;

                                                for(i=0;i<4;i++)
                                                {
                                                        if(i<blocks)
                                                                        lcd_char(i+3);
                                                        else
                                                                        lcd_char(' ');
                                                }
                                                        lcd_int(fuel);
                                                        lcd_char('%');
                                        }
                                }
                                delay_ms(200);

                                if(blink1)
                                {               if(eint_flg1 == 1)
                                                {
                                                        left();
                                                }
                                                eint_flg1 = 0;
                                                flg1= 1;
                                                lcd_cmd(0xDe);
                                                lcd_char(' ');

                                                delay_ms(500);

                                                lcd_cmd(0xDe);
                                                lcd_char(1);

                                }
                                else
                                {               if(flg1 == 1)
                                                {
                                                        left();
                                                }
                                                flg1 = 0;
                                                lcd_cmd(0xDe);
                                                lcd_char(1);
                                }

                                lcd_cmd(0xE0);
                                lcd_char(2);

                                if(blink2)
                                {
                                                if(eint_flg2 == 1)
                                                {
                                                        right();
                                                }
                                                eint_flg2 = 0;
                                                flg2 = 1;
                                                lcd_cmd(0xE2);
                                                lcd_char(' ');

                                                delay_ms(500);

                                                lcd_cmd(0xE2);
                                                lcd_char(0);                   
                                }
                                else
                                {
                                                if(flg2 == 1)
                                                {
                                                        right();
                                                }
                                                flg2 = 0;


                                                lcd_cmd(0xE2);
                                                lcd_char(0);
                                }
        }
}

void left(void)
{
                CANF txF;
                airbag_trigger();
                IODIR0 |= 1 << TX_LED;

                txF.ID = 1;
                txF.bfv.RTR = 0;
                txF.DATA1 = 0x01;
                //txF.DATA2 = 0;
                txF.bfv.DLC = 2;

                can1_tx(txF);

                IOPIN0 ^= 1 << TX_LED;
                flg1 = 0;

}
void right(void)
{
                CANF txF;
                airbag_trigger();

        IODIR0 |= 1 << TX_LED;

        txF.ID = 1;
        txF.bfv.RTR = 0;
        txF.DATA1 = 0x02;
   //txF.DATA2 = 0;
        txF.bfv.DLC = 2;

                can1_tx(txF);
                IOPIN0 ^= 1 << TX_LED;

                flg2 = 0;

}

