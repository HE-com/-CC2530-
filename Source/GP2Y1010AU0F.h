#ifndef GP2Y1010AU0F_H
#define GP2Y1010AU0F_H

#include <ioCC2530.h>

typedef unsigned short  uint16;
typedef unsigned char uchar;
typedef unsigned int uint;

#define GP2Y_PUL P0_4  
#define GP2Y_PUL_BIT 0x10
#define GP2Y_A0 P0_6  
#define GP2Y_A0_BIT 0x40 

void GP2Y1010AU0F_Init(void);

uint16 GP2Y1010AU0F_ReadPM25(void);

#endif