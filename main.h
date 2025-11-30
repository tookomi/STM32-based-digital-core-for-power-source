#include "stm32l0xx.h"
#include "stm32l0xx_ll_usart.h"
#include "Init.h"


uint16_t MaxCurrent[6]={500,500,250,250,100,25};//needs to be calcutated. Values are for Voltage!!!
uint8_t ChannelCount=0;
uint8_t MultiplwxOnOff=0;
uint8_t PWM_counter=0;//uint8_t PWM_fail_flag[6]={0,0,0,0,0,0};
uint8_t packege_started=0;
uint8_t resNum=0;

union 
  {
	 uint32_t all[2];
  struct
	 {
	 	uint8_t start;
		uint8_t PWM_width[6];
		uint8_t stop;
	 }data;
  
  }RData;

typedef union{
  	uint16_t Byte;
		  struct {
				uint16_t data :11;
				uint8_t Parity :1;
				uint8_t Channel:3;
				uint8_t Type:1;
			 } TData;
}TUnion;

typedef union{
	uint8_t Bytes[24];
	struct 
	{
	  TUnion U0;
	  TUnion I0;
	  TUnion U1;
	  TUnion I1;
	  TUnion U2;
	  TUnion I2;
	  TUnion U3;
	  TUnion I3;
	  TUnion U4;
	  TUnion I4;
	  TUnion U5;
	  TUnion I5;
	}Data;
}Msg;
union{
  uint8_t Bytes[12];
  TUnion Res[6];
}package;
Msg adc;


//void TIM6_DAC_IRQHandler(void);

void writeRes();

uint8_t USART_ADC;

uint8_t Type[4]={0,1,2,3};
