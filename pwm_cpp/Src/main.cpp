#include <stdint.h>
#include <stdio.h>
#include "stm32f405xx.h"
class pwm
{
    public:

	void pc6_tim3_pwm_config(void )
	{
		RCC->AHB1ENR|=(1<<0);
		RCC->AHB1ENR|=(1<<1);  	//Port b enable
		RCC->AHB1ENR|=(1<<2);   //port c enable
		GPIOC->MODER&=~(1<<12);   //pc6 output
		GPIOC->MODER|=(1<<13);
		GPIOB->MODER&=~(1<<14);    //pb7switchinput
		GPIOB->MODER&=~(1<<15);
		GPIOB->MODER&=~(1<<6);    //pb3switchinput
		GPIOB->MODER&=~(1<<7);
		GPIOB->MODER&=~(1<<8);    //pb4switchinput
		GPIOB->MODER&=~(1<<9);
		GPIOA->MODER&=~(1<<30);    //pa15switchinput
		GPIOB->MODER&=~(1<<31);

		GPIOC->AFR[0]=(2<<24);
		RCC->APB1ENR|=(1<<1);
		TIM3->PSC=0;
		TIM3->CNT=0;
		TIM3->CCMR1|=(1<<3);// Enabling OCX bit for  CCR1 preload reg
		TIM3->CCMR1|=(6<<4);//enabling PWM mode
		TIM3->CCER|=(3<<0);//enabling the output
		TIM3->CR1|=(1<<0);//Enabling Timer

		while(!(TIM3->SR & (1<<0)));
		TIM3->SR &=~(1<<0);

	}
	void tim3_pc6_set_dutycycle(uint32_t freq, uint32_t duty_cycle, uint8_t channel)
	{
		  TIM3->ARR=(16000000/freq)-1;
		  TIM3->CCR1=(duty_cycle*((TIM3->ARR)+1))/100;
	}
};
int main()
{
	pwm obj;
	obj.pc6_tim3_pwm_config();
	while(1)
	{
	  if(!(GPIOB->IDR & 1<<7))
		{
	        obj.tim3_pc6_set_dutycycle(10000,10,1);
	        // for (int i=0;i<3000000;i++);
		}
	  if(!(GPIOB->IDR & 1<<3))
	  {
	     obj.tim3_pc6_set_dutycycle(10000,40,1);
	      //for (int i=0;i<3000000;i++);
	  }
	  if(!(GPIOB->IDR & 1<<4))
	  {
	     obj.tim3_pc6_set_dutycycle(10000,80,1);
	    //  for (int i=0;i<3000000;i++);
	  }
	  if(!(GPIOA->IDR & 1<<15))
	  {
		  obj.tim3_pc6_set_dutycycle(10000,100,1);
		 // for (int i=0;i<3000000;i++);
	  }
}
}
