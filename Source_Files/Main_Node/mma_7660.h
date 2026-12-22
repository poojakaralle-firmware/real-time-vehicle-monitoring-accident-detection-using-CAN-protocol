#ifndef _MMA7660_H_
#define _MMA7660_H_

#include "type.h"

#define MMA7660_SA      0x98   // 0x4C << 1 (WRITE)
#define MMA7660_SA_R    0x99   // READ

// Registers
#define MMA_XOUT    0x00
#define MMA_YOUT    0x01
#define MMA_ZOUT    0x02
#define MMA_TILT    0x03
#define MMA_SRST    0x04
#define MMA_SPCNT   0x05
#define MMA_INTSU   0x06
#define MMA_MODE    0x07
#define MMA_SR      0x08

void mma7660_init(void);
u8 mma7660_read(u8 reg);
void mma7660_write(u8 reg, u8 data);
s8 mma7660_get_x(void);
s8 mma7660_get_y(void);
s8 mma7660_get_z(void);
//u32 airbag_trigger(void);

#endif

