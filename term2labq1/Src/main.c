#include "stm32f405xx.h"
#include <stdint.h>
uint8_t ch;
void USART3_init(void);
void USART3_write(uint8_t);
uint8_t USART3_read(void);
void delay(int);

int main (void)
{
    USART3_init();
    while(1)
    {
    	if((GPIOB->IDR&(1<<3))==0)
          {
    		USART3_write('O');
    		delay(10);
    		ch=USART3_read(); //reading & storing in the variable
          }

    	 if((GPIOB->IDR&(1<<4))==0)
    	 {
    	      USART3_write('T');
    	      delay(10);
    	      ch=USART3_read();
    	 }

    }
}

void USART3_init (void)
{
    RCC->AHB1ENR |= (1<<2)|(1<<1)|(1<<0);         // Enable GPIOC clock
    RCC->APB1ENR |= (1<<18);       //Enable USART3 clock

    GPIOB->MODER &=~(1<<6);
    GPIOB->MODER &=~(1<<7);

    GPIOB->MODER &=~(1<<9);
    GPIOB->MODER &=~(1<<8);

    GPIOB->MODER &=~(1<<14);
    GPIOB->MODER &=~(1<<15);

                                  //PC10 is the TX PIN for USART3

   GPIOC->MODER &=~(3<<20);      //PC10 cleared  bit 21,20
   GPIOC->MODER |=(1<<21);      //PC10 in AFR mode, set bit 21
   GPIOC->AFR[1] &= ~(0XF<<8);
   GPIOC->AFR[1] |= (7<<8);

                             //PC11 is the RX PIN for USART3

   GPIOC->MODER &=~(3<<22);
   GPIOC->MODER |=(1<<23);
   GPIOC->AFR[1] &= ~(0XF<<12);
   GPIOC->AFR[1] |= (7<<12);


    USART3->BRR = 0x0683;          //9600 baud
    USART3->CR1 |= (0XC<<0);
    USART3->CR2 =0;
    USART3->CR3 = 0;
    USART3->CR1 |= (1<<13);
}





void USART3_write (uint8_t ch1)//write
{
    while (!(USART3->SR & (1<<7))) {}
    USART3->DR = (ch1 & 0xFF);
    while(!(USART3->SR&(USART_SR_TC)));

}


uint8_t USART3_read(void)//read
{
    while (!(USART3->SR &(1<<5))) {}
    return USART3->DR;
}
void delay(int n)
{
    int i;
    for (; n > 0; n--)
        for (i = 0; i < 2000; i++) ;
}
