#include "stm32f405xx.h"
// Tx RX pin 51 & 52 to be used
uint8_t read_Ch;
uint8_t ch;
uint8_t flag1=0, flag2=0;

void USART3_init(void);
void USART3_write_1(uint8_t);
uint8_t USART3_read_1(void);

void USART3_write_2(uint8_t);
uint8_t USART3_read_2(void);
void delayMs(int);

int main (void) {
    USART3_init();

    GPIOB->MODER &=~(3<<7);
    GPIOB->MODER &=~(3<<3);


    while(1) {
    	if(!(GPIOB->IDR &(1<<7))){
    		delayMs(100);
    		flag1=!flag1;
    		flag2=0;

    	}
    	if(!(GPIOB->IDR &(1<<3))){
    		delayMs(100);
    		flag2=!flag2;
    		flag1=0;
    	}

    	if(flag1){
    		USART3_write_1('Y');
    		delayMs(10);
    		read_Ch = USART3_read_1();
    	}
    	if(flag2){
    		USART3_write_2('N');
    		delayMs(10);
    		read_Ch = USART3_read_2();
    	}
    }
}






void USART3_init (void) {
    RCC->AHB1ENR |= (1<<2)|(1<<1);  // Enable GPIOC clock
    RCC->APB1ENR |= (1<<18);       //Enable USART3 clock
    //ENABLING & CONFIGURING PC10 ,  the TX PIN for USART3
   GPIOC->MODER &=~(3<<20);
   GPIOC->MODER |=(1<<21);
   GPIOC->AFR[1] &= ~(0XF<<8);
   GPIOC->AFR[1] |= (7<<8);

   //ENABLING & CONFIGURING PC11 ,  the RX PIN for USART3
   GPIOC->MODER &=~(3<<22);
   GPIOC->MODER |=(1<<23);
   GPIOC->AFR[1] &= ~(0XF<<12);
   GPIOC->AFR[1] |= (7<<12);
   //USART3 Settings
    USART3->BRR = 0x0683;
    USART3->CR1 |= (0XC<<0);
    USART3->CR2 =0;
    USART3->CR3 = 0;
    USART3->CR1 |= (1<<13);
}



void USART3_write_1 (uint8_t ch) {

    while (!(USART3->SR & (1<<7))) {}
    USART3->DR = (ch & 0xFF);
}

void USART3_write_2 (uint8_t ch1) {

    while (!(USART3->SR & (1<<7))) {}
    USART3->DR = (ch1 & 0xFF);
}



uint8_t USART3_read_1(void) {

    while (!(USART3->SR &(1<<5))) {}
    return USART3->DR;
}


uint8_t USART3_read_2(void) {

    while (!(USART3->SR &(1<<5))) {}
    return USART3->DR;
}


void delayMs(int n) {
    int i;
    for (; n > 0; n--)
        for (i = 0; i <2000; i++) ;
}
