#include "Init.h"
#include "stm32l0xx_ll_usart.h"
void CLK_settings()
{
/*=============AFter reset MSI is used as SYSCLK. Its Freq is around 2.097MHz=======
===================All of CLK buses are not devided after reset===============
========================Changing SYSCLK to HSI16,Its 16MHz========================*/
RCC->CR |= RCC_CR_HSION;
RCC->CR |= RCC_CR_HSIKERON;
RCC->CFGR |= RCC_CFGR_MCOSEL_1;
RCC->CFGR |= RCC_CFGR_SW_0;
}
/********clk enable function*******/
void CLK_enable()
{                      
  RCC->APB2ENR |= RCC_APB2ENR_ADCEN;
  RCC->IOPENR |= RCC_IOPENR_IOPAEN;
  RCC->IOPENR |= RCC_IOPENR_IOPBEN;
  RCC->IOPENR |= RCC_IOPENR_IOPCEN;
  RCC->APB1ENR |= RCC_APB1ENR_TIM2EN;
  RCC->APB2ENR |= RCC_APB2ENR_TIM22EN;
  RCC->APB1ENR |= RCC_APB1ENR_TIM6EN;
  //RCC->AHBENR |= RCC_AHBENR_DMA1EN;
  //RCC->AHBENR |= RCC_AHBENR_DMAEN;
  RCC->APB2ENR |= RCC_APB2ENR_USART1EN;
}
void timer_init()
{
  TIM6 ->CR1 |= TIM_CR1_ARPE;
  TIM6->CR1 |= TIM_CR1_URS;
  //TIM6->DIER |= TIM_DIER_UIE;
  TIM6->PSC = 16000;
  TIM6->ARR = 250;
}
/********configurationg GPIO modes function*******/
void IO_config(){ 
  GPIOB->MODER &= ~GPIO_MODER_MODE3;      //TIM2_CH2
  GPIOB->MODER |= GPIO_MODER_MODE3_1;        
  GPIOB->MODER &= ~GPIO_MODER_MODE10;     //TIM2_CH3
  GPIOB->MODER |= GPIO_MODER_MODE10_1;
  GPIOB->MODER &= ~GPIO_MODER_MODE11;     //TIM2_CH4
  GPIOB->MODER |= GPIO_MODER_MODE11_1;
  GPIOB->AFR[1] |= 0x00002200;            //alternate function is TIM2_CH3,4
  GPIOA->MODER &= ~GPIO_MODER_MODE15;     //TIM2_CH1
  GPIOA->MODER |= GPIO_MODER_MODE15_1;
  GPIOA->AFR[1] |= 0x50000000;            //alternate function is TIM2_CH1
  GPIOB->MODER &= ~GPIO_MODER_MODE4;     //TIM22_CH1
  GPIOB->MODER |= GPIO_MODER_MODE4_1;
  GPIOB->MODER &= ~GPIO_MODER_MODE5;     //TIM22_CH2
  GPIOB->MODER |= GPIO_MODER_MODE5_1;
  GPIOB->AFR[0] |= 0x00442000;            //alternate function is TIM22_CH1,2; TIM2_CH2
  GPIOA->MODER &=~ GPIO_MODER_MODE8_1;    //12V bus on/off
  GPIOA->MODER &=~ GPIO_MODER_MODE11_1;   //5V bus on/off
  GPIOA->MODER &=~ GPIO_MODER_MODE12_1;   //3.3V bus jb/off
  GPIOB->MODER &=~ GPIO_MODER_MODE2_1;    //1.8V bus on/off
  GPIOB->MODER &=~ GPIO_MODER_MODE6_1;    //1.0V bus on/off
  GPIOB->MODER &=~ GPIO_MODER_MODE7_1;    //0.85 bus on/off
  GPIOA->MODER &= ~(GPIO_MODER_MODE9 | GPIO_MODER_MODE10);
  GPIOA->MODER |= GPIO_MODER_MODE9_1 | GPIO_MODER_MODE10_1; 
  GPIOA->AFR[1] |= 0x00000440;            //alternate function is USART
/*===chennels occupated===
===========PA 0-7,15,[PA9,10 might be occupated by USART1]===========
===PB 0-1,3-5,10-11==
===PA8,11-12,PB2, 6-7 - control of relay===
===PA13-14 - doesnt working===*/
}

/********PWM function*******/
void TIM2_PWM(){
  TIM2->CCMR1 &=~TIM_CCMR1_CC1S;
  TIM2->CCMR1 &=~TIM_CCMR1_CC2S;
  TIM2->CCMR2 &=~TIM_CCMR2_CC3S;
  TIM2->CCMR2 &=~TIM_CCMR2_CC4S;
  TIM2->PSC |= 0;                  //TIM2 clk is now devided by 1.Its now 16MHz
  TIM2->ARR &=0;
  TIM2->ARR |= 160;               //PWM period is 10us
  TIM2->CR1 &= ~TIM_CR1_DIR;
  TIM2->CR1 |= TIM_CR1_ARPE; 
  TIM2->CCMR1 |= TIM_CCMR1_OC1PE;
  TIM2->CCMR1 |= TIM_CCMR1_OC1M_1;
  TIM2->CCMR1 |= TIM_CCMR1_OC1M_2;
  TIM2->CCMR1 |= TIM_CCMR1_OC2PE;
  TIM2->CCMR1 |= TIM_CCMR1_OC2M_1;
  TIM2->CCMR1 |= TIM_CCMR1_OC2M_2;
  TIM2->CCMR2 |= TIM_CCMR2_OC3PE;
  TIM2->CCMR2 |= TIM_CCMR2_OC3M_1;
  TIM2->CCMR2 |= TIM_CCMR2_OC3M_2;
  TIM2->CCMR2 |= TIM_CCMR2_OC4PE;
  TIM2->CCMR2 |= TIM_CCMR2_OC4M_1;
  TIM2->CCMR2 |= TIM_CCMR2_OC4M_2;
  TIM2->CCER |= TIM_CCER_CC1E;
  TIM2->CCER |= TIM_CCER_CC2E;
  TIM2->CCER |= TIM_CCER_CC3E;
  TIM2->CCER |= TIM_CCER_CC4E;
  TIM2->CCR1 = 0;
  TIM2->CCR2 = 0;
  TIM2->CCR3 = 0;
  TIM2->CCR4 = 0;
  TIM2->CR1 |= TIM_CR1_CEN;
  TIM2->EGR |= TIM_EGR_UG;
}
void TIM22_PWM(){
  TIM22->CCMR1 &=~TIM_CCMR1_CC1S;
  TIM22->CCMR1 &=~TIM_CCMR1_CC2S;
  TIM22->PSC |= 0;                  //TIM2 clk is now devided by 0.Its now 16MHz
  TIM22->ARR &=0;
  TIM22->ARR |= 160;               //PWM period is 10us
  TIM22->CR1 &= ~TIM_CR1_DIR;
  TIM22->CR1 |= TIM_CR1_ARPE; 
  TIM22->CCMR1 |= TIM_CCMR1_OC1PE;
  TIM22->CCMR1 |= TIM_CCMR1_OC1M_1;
  TIM22->CCMR1 |= TIM_CCMR1_OC1M_2;
  TIM22->CCMR1 |= TIM_CCMR1_OC2PE;
  TIM22->CCMR1 |= TIM_CCMR1_OC2M_1;
  TIM22->CCMR1 |= TIM_CCMR1_OC2M_2;
  TIM22->CCER |= TIM_CCER_CC1E;
  TIM22->CCER |= TIM_CCER_CC2E;
  TIM22->CCR1 |= 0;
  TIM22->CCR2 |= 0;
  TIM22->CR1 |= TIM_CR1_CEN;
  TIM22->EGR |= TIM_EGR_UG;
}
void USART_settings(){
  USART1->CR1 |= USART_CR1_TE;
  USART1->CR1 |= USART_CR1_RE;
  USART1->BRR = 1667;             //baud rate is 9600
  //USART1->CR3 |= USART_CR3_DMAR;
  
  //USART1->CR3 |= USART_CR3_DMAT;
  
  USART1->CR1 |= USART_CR1_UE;
}
/********ADC options, calibration and enable function*******/
void ADC_init(){
/*==========================List of chennels==========================
==PA0--------ADC_IN0==
==PA1--------ADC_IN1==
==PA2--------ADC_IN2==
==PA3--------ADC_IN3=
==PA4--------ADC_IN4==
==PA5--------ADC_IN5==
==PA6--------ADC_IN6==
==PA7--------ADC_IN7==
==PB0--------ADC_IN8==
==PB1--------ADC_IN9==
*/
  //ADC->CCR |= ADC_CCR_PRESC_0;            //ADC clk is now 8MHz(asynch clock, HSI16 as source)
  //ADC1->SMPR |= ADC_SMPR_SMP_0;
  ADC1->CR |= ADC_CR_ADCAL;
  ADC1->CFGR1 |= ADC_CFGR1_WAIT;
  while((ADC1->ISR & ADC_ISR_EOCAL)==0);
  ADC1->ISR |= ADC_ISR_EOCAL;
  ADC1->ISR |=ADC_ISR_ADRDY;
  ADC1->CR |= ADC_CR_ADEN;
  while ((ADC1->ISR & ADC_ISR_ADRDY) == 0);
  ADC1->CHSELR |= 0x1;             
}
void Init()
{
  CLK_settings();
  CLK_enable();
  IO_config();
  timer_init();
  ADC_init();
  USART_settings();
  
}