#include "stm32f405xx.h"
#include <stdint.h>
void ms_delay(uint32_t n)
{
	RCC->APB1ENR |=(1<<0);//CLOCK ENABLE FOR TIM2
	TIM2->PSC = 10000;//PRESCALAR SET TO 16K
	TIM2->ARR = 160;//AUTO RELOAD SET TO 1000;
	TIM2->CR1 |=(1<<0);//ENABLE THE COUNTER REGISTER
	// n REPRESENT THE DELAY I.E 1 FOR 1SEC DEALY AND 5 FOR 5 SECONDS DELAY ETC..
	for(uint32_t i =0;i<n;i++)
	{
		while(!(TIM2->SR & (1<<0)));//WAIT UNTIL UIF(UPDATE INTERRUPT FLAG) IS SET
		TIM2->SR &=~(1<<0);//CLEAR THE FLAG
	}
}

uint32_t count =0;

void EXTI4_IRQHandler(void){
	if(((EXTI->PR)>>4)&1)
	{
		count = count+1;
		GPIOC->MODER &= ~(1<<13);//PC6
		GPIOC->MODER |= (1<<12);
		//led 2
		GPIOB->MODER&=~(1<<31);
		GPIOB->MODER|=(1<<30);

		//led 3
		GPIOB->MODER&=~(1<<29);
		GPIOB->MODER|=(1<<28);


		ms_delay(1);
		GPIOC->ODR&=~(1<<6);
		ms_delay(1);
		GPIOC->ODR|=(1<<6);
		ms_delay(1);
		GPIOB->ODR&=~(1<<15);
		ms_delay(1);

		GPIOB->ODR|=(1<<15);
		ms_delay(1);
		GPIOB->ODR&=~(1<<14);
		ms_delay(1);
		GPIOB->ODR|=(1<<14);
		ms_delay(1);
		EXTI->PR = (1<<4);
	}
}


int main(void){
	RCC->AHB1ENR |=(1<<2)|(1<<1);
	GPIOB->MODER |=(1<<26);//PB13
	GPIOB->MODER &=~(1<<27);
	GPIOB->MODER &=~(3<<8);//SWITCH PB4
	RCC->APB2ENR |=(1<<14);

	SYSCFG->EXTICR[1] |=(1<<0);

	EXTI->RTSR |=(1<<4);
	EXTI->IMR |=(1<<4);

	NVIC_SetPriority(EXTI4_IRQn,1);
	NVIC_EnableIRQ(EXTI4_IRQn);

	while(1)
	{

		GPIOB->ODR^=(1<<13);

		ms_delay(1);

	}
	return 0;
}
