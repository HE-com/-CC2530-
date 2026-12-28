#ifndef GM01_H
#define GM01_H

#include <ioCC2530.h>

typedef unsigned char uint8;
typedef unsigned char uchar;
typedef unsigned int uint;

#define GM01_A0 P0_5
#define GM01_A0_BIT 0x20  

void GM01_Init(void);

uint8 GM01_ReadLight(void);

#endif