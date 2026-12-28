#include <ioCC2530.h>
#include "DHT11.h"
#include "OnBoard.h"

uchar ucharFLAG, uchartemp;
uchar shidu_shi, shidu_ge, wendu_shi, wendu_ge = 4;
uchar ucharT_data_H, ucharT_data_L, ucharRH_data_H, ucharRH_data_L, ucharcheckdata;
uchar ucharT_data_H_temp, ucharT_data_L_temp, ucharRH_data_H_temp, ucharRH_data_L_temp, ucharcheckdata_temp;
uchar ucharcomdata;

static uchar last_valid_temp_shi = 0;
static uchar last_valid_temp_ge = 0;
static uchar last_valid_humi_shi = 0;
static uchar last_valid_humi_ge = 0;

void Delay_us(uint us)
{
  while(us--)
  {
    MicroWait(1);  
  }
}
void Delay_10us(void)
{
  MicroWait(10);
}

void Delay_ms(uint Time)
{
  unsigned char i;
  while(Time--)
  {
    for(i=0;i<100;i++)
      Delay_10us();
  }
}

void COM(void)
{
  uchar i;
  for(i=0;i<8;i++)
  {
    ucharFLAG=2;
    while((!DATA_PIN) && ucharFLAG++);
    Delay_10us();
    Delay_10us();
    Delay_10us();
    uchartemp=0;

    if(DATA_PIN)uchartemp=1;
    ucharFLAG=2;
    while((DATA_PIN) && ucharFLAG++);
    if(ucharFLAG==1)break;

    ucharcomdata<<=1;
    ucharcomdata|=uchartemp;
  }
}

void DHT11_Init(void)
{
  P0DIR |= DATA_BIT; 
  DATA_PIN = 1;     
}

void DHT11(void)
{
  DATA_PIN=0;
  Delay_ms(19);
  DATA_PIN=1;

  P0DIR &=~0x80;
  Delay_10us();
  Delay_10us();
  Delay_10us();
  Delay_10us();
  if(!DATA_PIN)
  {
    ucharFLAG=2;
    while((!DATA_PIN)&&ucharFLAG++);
    ucharFLAG=2;
    while((DATA_PIN)&&ucharFLAG++);

    COM();
    ucharRH_data_H_temp=ucharcomdata;
    COM();
    ucharRH_data_L_temp=ucharcomdata;
    COM();
    ucharT_data_H_temp=ucharcomdata;
    COM();
    ucharT_data_L_temp=ucharcomdata;
    COM();
    ucharcheckdata_temp=ucharcomdata;
    DATA_PIN=1;

    uchartemp = (ucharT_data_H_temp + ucharT_data_L_temp + ucharRH_data_H_temp + ucharRH_data_L_temp);
    if(uchartemp==ucharcheckdata_temp)
    {
      ucharRH_data_H=ucharRH_data_H_temp;
      ucharRH_data_L=ucharRH_data_L_temp;
      ucharT_data_H=ucharT_data_H_temp;
      ucharT_data_L=ucharT_data_L_temp;
      ucharcheckdata=ucharcheckdata_temp;
    }
    
    if (ucharT_data_H >= 0 && ucharT_data_H <= 50) {
      wendu_shi = ucharT_data_H / 10;
      wendu_ge = ucharT_data_H % 10;
      last_valid_temp_shi = wendu_shi;
      last_valid_temp_ge = wendu_ge;
    } else {
      wendu_shi = last_valid_temp_shi;
      wendu_ge = last_valid_temp_ge;
    }

    if (ucharRH_data_H >= 20 && ucharRH_data_H <= 90) {
      shidu_shi = ucharRH_data_H / 10;
      shidu_ge = ucharRH_data_H % 10;
      last_valid_humi_shi = shidu_shi;
      last_valid_humi_ge = shidu_ge;
    } else {
      shidu_shi = last_valid_humi_shi;
      shidu_ge = last_valid_humi_ge;
    }
  }
  else
  {
    wendu_shi = last_valid_temp_shi;
    wendu_ge = last_valid_temp_ge;
    shidu_shi = last_valid_humi_shi;
    shidu_ge = last_valid_humi_ge;
  }
  P0DIR |= 0x80;
}