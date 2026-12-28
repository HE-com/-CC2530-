#include "GP2Y1010AU0F.h"
#include "OnBoard.h"
#include "DHT11.h"

void GP2Y1010AU0F_Init(void) {
  P0SEL &= ~GP2Y_PUL_BIT;  
  P0DIR |= GP2Y_PUL_BIT; 
  GP2Y_PUL = 0;         
  
  P0SEL |= GP2Y_A0_BIT;   
  APCFG |= GP2Y_A0_BIT; 
}

uint16 GP2Y1010AU0F_ReadPM25(void) {
  uint16 adcValue;
  uint16 pm25;

  GP2Y_PUL = 1;
  Delay_ms(10);  
  GP2Y_PUL = 0;

  Delay_us(300);

  ADCCON3 = 0x86;  
  while (!(ADCCON1 & 0x80));  
  adcValue = ADCH << 8 | ADCL;

  pm25 = (uint16)((0.17 * (adcValue * 3300.0 / 4095.0)) - 0.1);
  
  if (pm25 > 1000) {
    return 0; 
  }
  
  return pm25;
}