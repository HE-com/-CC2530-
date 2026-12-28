#include "GM01.h"
#include "OnBoard.h"

static uint8 last_valid_light = 0;

void GM01_Init(void) {
  P0SEL |= GM01_A0_BIT;  
  APCFG |= GM01_A0_BIT;  
}

uint8 GM01_ReadLight(void) {
  uint16 adcValue;
  uint8 light;
  
  ADCCON3 = 0x85;  
  while (!(ADCCON1 & 0x80)); 
  adcValue = ADCH << 8 | ADCL;
  light = (uint8)(adcValue >> 4); 

  if (light >= 10 && light <= 240) {
    last_valid_light = light;  
    return light;
  } else {
    return last_valid_light;  
  }
}