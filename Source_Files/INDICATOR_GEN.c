#include<LPC21XX.h>
#include"delay.h"
#include"can.h"
#include"can_defines.h"
#include"type.h"
#include"lcd.h"
#include"lcd_defines.h"
#include"indicator.h"

#define TX_LED 0


volatile u32 blink1 = 0,blink2 =0,eint_flg1 = 0 , eint_flg2 = 0;
void eint0_isr(void) __irq
{
        //flag1 = !flag1
/*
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
*/
                blink1 = !blink1;
                blink2 = 0;
                eint_flg1 = 1;


        EXTINT = 1<<0;
        VICVectAddr = 0;

}

void eint2_isr(void) __irq
{
                //CANF txF = {0};
                //       airbag_trigger();
/*      CANF txF;
                airbag_trigger();
                //      cnt =0;

        IODIR0 |= 1 << TX_LED;

        txF.ID = 1;
        txF.bfv.RTR = 0;
        txF.DATA1 = 0x02;
   //txF.DATA2 = 0;
        txF.bfv.DLC = 2;

                can1_tx(txF);
                IOPIN0 ^= 1 << TX_LED;
*/
                blink2 = !blink2;
                blink1 = 0;
                eint_flg2 = 1;
          EXTINT = 1<<2;

          VICVectAddr = 0;
}

void ext_int_init(void)
{
        PINSEL0 |= EINT0_0_1|
                           EINT2_0_7;
                        //   EINT3_0_9;

        VICIntEnable = 1 << EINT0_VIC_CHNO|
                                   1 << EINT2_VIC_CHNO;
                                  // 1 << EINT3_VIC_CHNO
                //                 1 << EINT3_VIC_CHNO;


        //VICIntSelect = 1<<EINT0_VIC_CHNO;// default all are IRQ

        //VICDefVectAddr = (u32) eint0_isr;

        VICVectCntl0 = (1 << 5)| EINT0_VIC_CHNO;

        VICVectAddr0 = (s32) eint0_isr;

        VICVectCntl1 =(1<<5) | EINT2_VIC_CHNO;

        VICVectAddr1 = (s32) eint2_isr;



        //EXTINT = 0 //default all are enable

        EXTMODE = 1 << 0|
                          1 << 2;
                         // 1 << 3;
                          //1 << 3; // edge_triggered

        //EXTPOLLAR = 0 default falling edge

        //IODIR1 |= 1 << EINT0_STATUS_LED|
                        //  1   << EINT1_STATUS_LED|
                //        1     << EINT2_STATUS_LED|
                         // 1   << EINT3_STATUS_LED;

}

