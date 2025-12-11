#include "stm32f405xx.h"
#include <stdint.h>
uint32_t result;
uint32_t result1;
int main(void)
{


	//SET PC6 FOR LED
	RCC->AHB1ENR |=(7<<0);//ENABLE GPIOC CLK

	GPIOC->MODER &=~(3<<12);// PC6 LED
	GPIOC->MODER |=(1<<12);

	GPIOB->MODER &=~(3<<26);//PB13 LED
	GPIOB->MODER |=(1<<26);
	GPIOB->MODER &=~(3<<28);//PB14 LED
	GPIOB->MODER |=(1<<28);
	GPIOB->MODER &=~(3<<30);//PB15 LED
	GPIOB->MODER |=(1<<30);

	//PC2 FOR POT INPUT
	RCC->AHB1ENR |=(1<<2);//ENABLE GPIOC CLK
	GPIOC->MODER &=~(3<<4);// PC2 POT
	GPIOC->MODER |=(3<<4);

	//ADC1
	RCC->APB2ENR|=(1<<8);//ENABLE ADC1 CLK
	ADC1->CR2=0;
	ADC1->SQR3|=(0xC<<00);//CONV SEQ STARTS AT CH 1

	//SQR1 IS 0000:1 CONVERSION
	ADC1->SQR1=0;//CONV SEQ LENGTH IS 1
	ADC1->CR2|=1;//ENABLE ADC1
	GPIOC->ODR|=(1<<6);
	GPIOB->ODR|=(1<<15);
	GPIOB->ODR|=(1<<14);
	GPIOB->ODR|=(1<<13);
	while(1)
	{
		ADC1->CR2|=(1<<30);//START A CONV AT REG CHANNEL
		while(!(ADC1->SR&2)){}//WAIT FOR CONV CMPLT
		result=ADC1->DR;//READ CONV RESULT
		result1=(result*100/4095);
		if(result1>25)
		{
			GPIOC->ODR&=~(1<<6);//PC6 LED ON
			GPIOB->ODR|=(1<<15);
			GPIOB->ODR|=(1<<14);
			GPIOB->ODR|=(1<<13);
		}
		if(result1>50)
		{
			GPIOC->ODR&=~(1<<6);
			GPIOB->ODR&=~(1<<15);
			GPIOB->ODR|=(1<<14);
			GPIOB->ODR|=(1<<13);
		}
		if(result1>75)
		{
			GPIOC->ODR&=~(1<<6);
			GPIOB->ODR&=~(1<<15);
			GPIOB->ODR&=~(1<<14);
			GPIOB->ODR|=(1<<13);
		}
		if(result1>90)
		{
			GPIOC->ODR&=~(1<<6);
			GPIOB->ODR&=~(1<<15);
			GPIOB->ODR&=~(1<<14);
			GPIOB->ODR&=~(1<<13);
			}
		else{
			GPIOC->ODR|=(1<<6);
			GPIOB->ODR|=(1<<15);
			GPIOB->ODR|=(1<<14);
			GPIOB->ODR|=(1<<13);

		}


	}


}
