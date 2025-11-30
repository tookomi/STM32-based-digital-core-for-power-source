#include "main.h"
#include <stdio.h>

void Structures_init()
{
    for (uint8_t i = 1; i < 25; i++)
  {
      //adc.Bytes[i]=adc.Bytes[i]&0xF7FF;
        adc.Bytes[i]=0;
  }
    adc.Data.I0.TData.Channel =0;//filling chennel num
    adc.Data.I1.TData.Channel =1;
    adc.Data.I2.TData.Channel =2;
    adc.Data.I3.TData.Channel =3;
    adc.Data.I4.TData.Channel =4;
    adc.Data.I5.TData.Channel =5;
    adc.Data.U0.TData.Channel =0;//filling chennel num
    adc.Data.U1.TData.Channel =1;
    adc.Data.U2.TData.Channel =2;
    adc.Data.U3.TData.Channel =3;
    adc.Data.U4.TData.Channel =4;
    adc.Data.U5.TData.Channel =5;
    adc.Data.I0.TData.Type =1;//filling chennel num
    adc.Data.I1.TData.Type =1;
    adc.Data.I2.TData.Type =1;
    adc.Data.I3.TData.Type =1;
    adc.Data.I4.TData.Type =1;
    adc.Data.I5.TData.Type =1;
    adc.Data.U0.TData.Type =0;//filling chennel num
    adc.Data.U1.TData.Type =0;
    adc.Data.U2.TData.Type =0;
    adc.Data.U3.TData.Type =0;
    adc.Data.U4.TData.Type =0;
    adc.Data.U5.TData.Type =0;
}

void transf_free(){
  while(!((USART1->ISR & USART_ISR_TC) == USART_ISR_TC)){}
  USART1->ICR |= USART_ICR_TCCF;
}

uint8_t Parity_Check(uint16_t data)
  {
	 uint8_t tmpResult=0;
	 
	 for(int i; i<16;i++)
		{
			if(data>>i & 0x1)
			  tmpResult++;
		}
	 
	 return (tmpResult%2);
  }


void writeRes()
{
  		//TIM2->CR1&=~TIM_CR1_CEN;
		//TIM22->CR1&=~TIM_CR1_CEN;
  		if (Parity_Check(package.Res[0].Byte)==0)
		  {
  		TIM2->CCR1 = package.Res[0].TData.data;
		  }
		if (Parity_Check(package.Res[1].Byte)==0)
		  {
		TIM2->CCR2 = package.Res[1].TData.data;
		  }
		if (Parity_Check(package.Res[2].Byte)==0)
		  {
		TIM2->CCR3 = package.Res[2].TData.data;
		  }
		if (Parity_Check(package.Res[3].Byte)==0)
		  {
		TIM2->CCR4 = package.Res[3].TData.data;
		  }
		if (Parity_Check(package.Res[4].Byte)==0)
		  {
		TIM22->CCR1 = package.Res[4].TData.data;
		  }
		if (Parity_Check(package.Res[5].Byte)==0)
		  {
		TIM22->CCR2 = package.Res[5].TData.data;
		  }
		//TIM2->CR1 |= TIM_CR1_CEN;
		//TIM22->CR1 |= TIM_CR1_CEN;
}


uint8_t Parity_Make(uint16_t object)	//send here word adress
  {
	uint8_t res=0; 
	for (int i=0; i<16;i++)
		 {
		  		if (object>>i & 0x1)
				  res++;
		 }
	return res%2;
  }

/*void Check()		//debug function
  {
	 for (int i=0; i<24;i=i+2)
	 {
  		adc.Bytes[i]=0x00;
	 	adc.Bytes[i+1]=0x0;
	 }
		Structures_init();
	 adc.Data.I0.TData.Parity=Parity_Make(adc.Data.I0.Byte);
	 adc.Data.I1.TData.Parity=Parity_Make(adc.Data.I1.Byte);
	 adc.Data.I2.TData.Parity=Parity_Make(adc.Data.I2.Byte);
	 adc.Data.I3.TData.Parity=Parity_Make(adc.Data.I3.Byte);
	 adc.Data.I4.TData.Parity=Parity_Make(adc.Data.I4.Byte);
	 adc.Data.I5.TData.Parity=Parity_Make(adc.Data.I5.Byte);
	 adc.Data.U0.TData.Parity=Parity_Make(adc.Data.U0.Byte);
	 adc.Data.U1.TData.Parity=Parity_Make(adc.Data.U1.Byte);
	 adc.Data.U2.TData.Parity=Parity_Make(adc.Data.U2.Byte);
	 adc.Data.U3.TData.Parity=Parity_Make(adc.Data.U3.Byte);
	 adc.Data.U4.TData.Parity=Parity_Make(adc.Data.U4.Byte);
	 adc.Data.U5.TData.Parity=Parity_Make(adc.Data.U5.Byte);
  }*/

void TIM6_Reset()			//interrupt for timer or USART_transmit
{       
   // USART1->TDR= 0xFF;
  	/*DMA1_Channel2->CCR &= ~DMA_CCR_EN;
	DMA1_Channel2->CMAR = (uint32_t)&adc.Bytes;
	DMA1_Channel2->CNDTR = 26;
	DMA1_Channel2->CCR |= DMA_CCR_EN;*/
  //Check();
  	transf_free();
   USART1->TDR=0xFF;
  for (int i=0;i<24;i++){
	transf_free();
   USART1->TDR=adc.Bytes[i];

  }
  	transf_free();
   USART1->TDR=0x00;
	 TIM6->SR=0;
}



void PWM_Change(uint32_t volatile *Reg,uint8_t value,uint8_t channel)
{
  if (*Reg<value){
      if(*Reg>PWM_counter)
          *Reg=PWM_counter;
  }
  else
    *Reg=value;
}

uint16_t get_ADC(uint8_t Channel)
  {
    ADC1->CHSELR = 1<<Channel;
    ADC1->CR |= ADC_CR_ADSTART;
    while((ADC1->ISR & ADC_ISR_EOS)==0);       //waiting for ADC to end convertion
    ADC1->ISR |= ADC_ISR_EOS |ADC_ISR_EOC;
    return ((ADC1->DR)>>1);
  }

void check_adc()
   {
switch (ChannelCount){
    case 0: 
      adc.Data.I4.TData.data=get_ADC(ChannelCount);
      adc.Data.I4.TData.Parity=Parity_Make(adc.Data.I4.Byte);
      break;
    case 1:
      adc.Data.U4.TData.data=get_ADC(ChannelCount);
      adc.Data.U4.TData.Parity=Parity_Make(adc.Data.U4.Byte);
     break;
    case 2:
      adc.Data.I3.TData.data=get_ADC(ChannelCount);
      adc.Data.I3.TData.Parity=Parity_Make(adc.Data.I3.Byte);
      break;
    case 3:
      adc.Data.U3.TData.data=get_ADC(ChannelCount);
		adc.Data.U3.TData.Parity=Parity_Make(adc.Data.U3.Byte);
      break;
    case 4:
      if (MultiplwxOnOff==0)
      {
        adc.Data.I0.TData.data=get_ADC(ChannelCount);
		  adc.Data.I0.TData.Parity=Parity_Make(adc.Data.I0.Byte);
      }
      else
      {
        adc.Data.U0.TData.data=get_ADC(ChannelCount);
		  adc.Data.U0.TData.Parity=Parity_Make(adc.Data.U0.Byte);
      }
      break;
    case 5:
      if(MultiplwxOnOff==0)
      {
        adc.Data.U5.TData.data=get_ADC(ChannelCount);
		  adc.Data.U5.TData.Parity=Parity_Make(adc.Data.U5.Byte);
      }
      else
      {
         adc.Data.I5.TData.data=get_ADC(ChannelCount);
          adc.Data.I5.TData.Parity=Parity_Make(adc.Data.I5.Byte);
      }
      break;
    case 6:
      adc.Data.I2.TData.data=get_ADC(ChannelCount);
		adc.Data.I2.TData.Parity=Parity_Make(adc.Data.I2.Byte);
      break;
    case 7:
      adc.Data.U2.TData.data=get_ADC(ChannelCount);
		adc.Data.U2.TData.Parity=Parity_Make(adc.Data.U2.Byte);
      break;
    case 8:
      adc.Data.I1.TData.data=get_ADC(ChannelCount);
		adc.Data.I1.TData.Parity=Parity_Make(adc.Data.I1.Byte);
      break;
    case 9:
      adc.Data.U1.TData.data=get_ADC(ChannelCount);
		adc.Data.U1.TData.Parity=Parity_Make(adc.Data.U1.Byte);
      break;
  }
	}

int main()
{  
  Init();
  TIM2_PWM();
  TIM22_PWM();
  Structures_init();
  TIM6->CR1 &=~TIM_CR1_OPM;
  TIM6->CR1 |= TIM_CR1_CEN;			//timer(500ms) starts
  while (1){
   check_adc();
   ChannelCount++
   ;
   if (ChannelCount==10)
    {                                                 //mult control and restart conversations
	  if(MultiplwxOnOff==1)
	  {
            MultiplwxOnOff=0;
            GPIOB->BSRR |= GPIO_BSRR_BR_8;                          //channels 4 and 5 are now measuring bus12Curr and bus0.85Curr
	  }
	 else 
          {
            MultiplwxOnOff=1;
            GPIOB->BSRR |= GPIO_BSRR_BS_8;                          //channels 4 and 5 are now measuring bus12V and bus0.85Curr
          }                               
     ChannelCount=0;                                                        //reset counter
     }
	
   if ((TIM6->SR && TIM_SR_UIF))
       TIM6_Reset(); 
	
	//Structures_init();
	
	if (USART1->ISR & USART_ISR_RXNE)		//if data received
	  {
		 if (packege_started==0)
			{
	  		if(USART1->RDR==0xFF)	//check if data is ok
			  packege_started=1;
		 	}
		 else
			if (resNum!=12)
			  {
					package.Bytes[resNum]=USART1->RDR;
					resNum++;
			  }
			if(USART1->RDR==0x01 &&  resNum==12)
			   {
			  		packege_started=0;
					resNum=0;
			  		writeRes();
				}
	  }
        
  };//end of while
}//end of main

