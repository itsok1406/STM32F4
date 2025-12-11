#include <stdint.h>
#include "stm32f405xx.h"

void gpio_init(void);
void delay_ms_timer2(uint32_t num);
void tim3_pc6_set_dutycycle(uint32_t freq, uint32_t duty_cycle, uint8_t channel);
void USART3_init (void);
void USART3_write (uint8_t ch);
uint8_t USART3_read(void);


uint32_t ignition=0;
uint32_t head_light=0;
uint32_t right_indicator=0;
uint32_t left_indicator=0;
uint32_t fuel_level;
uint16_t read_Ch;
//uint8_t cht=0,cht2=0,chh;
char status_msg='j';




void EXTI3_IRQHandler(void)
{
    //switch2 -  light
    head_light = head_light+1;
    if(head_light>3)
    	head_light=0;
    if((head_light==3 && left_indicator==1)||(head_light==3 && right_indicator==1))
        head_light = 0;
    EXTI->PR |= (1<<3);
}

void EXTI15_10_IRQHandler(void)
{
    //switch4 - left indicator
    left_indicator = !(left_indicator);
    right_indicator = 0;
    if(head_light==3)
        head_light = 2;
    EXTI->PR |= (1<<15); // clear the pending register
}

void EXTI4_IRQHandler(void)
{
    //switch3  - Right indicator
    right_indicator = !(right_indicator);
    left_indicator = 0;
    if(head_light==3)
        head_light = 2;
    EXTI->PR |= (1<<4);
}

void EXTI9_5_IRQHandler(void)
{
    //switch1 - ignition
    ignition = !(ignition);
    EXTI->PR |= (1<<7);
}


int main(void)

{

    gpio_init();

    while(1)

    {
    	if(ignition==1)
        {
            //led2
            GPIOB->ODR &= ~(1<<15);
            if(right_indicator==1)
            {
                //led3

                GPIOB->ODR &= ~(1<<14);
                GPIOC->ODR |= (1<<9);
                delay_ms_timer2(2);
                GPIOB->ODR |= (1<<14);
                GPIOC->ODR &= ~(1<<9);
                delay_ms_timer2(2);
            }
            else
            {
                GPIOB->ODR |= (1<<14);
                GPIOC->ODR &= ~(1<<9);
            }
            if(left_indicator==1)
            {
                //led4
                GPIOB->ODR &= ~(1<<13);
                GPIOC->ODR |= (1<<9);
                delay_ms_timer2(2);
                GPIOB->ODR |= (1<<13);
                GPIOC->ODR &= ~(1<<9);
                delay_ms_timer2(2);
            }
            else
            {
                GPIOB->ODR |= (1<<13);
                GPIOC->ODR &= ~(1<<9);
            }
            if(head_light==1)
            {
                //low beam
                tim3_pc6_set_dutycycle(10000, 10, 1);
            }
            else if(head_light==2)
            {
                //high beam
                tim3_pc6_set_dutycycle(10000, 90, 1);
            }
            else if(head_light==3)

            {
                //parking
                GPIOB->ODR &= ~(1<<14);
                GPIOB->ODR &= ~(1<<13);
                GPIOC->ODR |= (1<<9);
                delay_ms_timer2(1);
                GPIOB->ODR |= (1<<14);
                GPIOB->ODR |= (1<<13);
                GPIOC->ODR &= ~(1<<9);
                delay_ms_timer2(1);
            }
            else
            {
                tim3_pc6_set_dutycycle(10000, 0, 1);
                GPIOC->ODR &= ~(1<<9);
            }
        }
        else
        {
            GPIOB->ODR |= (1<<13);
            GPIOB->ODR |= (1<<15);
            GPIOB->ODR |= (1<<14);
            tim3_pc6_set_dutycycle(10000, 0, 1);
            GPIOC->ODR &= ~(1<<9);
            ignition=0;
            head_light=0;
            right_indicator=0;
            left_indicator=0;
        }
        ADC1->CR2 |= (1<<30);
        while(!(ADC1->SR & (1<<1)));
        fuel_level = (ADC1->DR)/41;
        USART3_init();          /* initialize USART3 */
        USART3_write(status_msg);
        read_Ch = USART3_read();
    }
}

void gpio_init(void)
{
    RCC->AHB1ENR |= (1<<0);
    RCC->AHB1ENR |= (1<<1);
    RCC->AHB1ENR |= (1<<2);
    RCC->AHB1ENR |= (1<<3);//enable AHB1 bus for port A,B,C and D
    RCC->APB2ENR |= (1<<14);//enable system configuration clock controller
    //ADC start
    RCC->APB2ENR |= (1<<8); //Enable APB2 bus for ADC1
    GPIOC->MODER &= ~(3<<4);
    GPIOC->MODER |= (3<<4); //Set Analog output mode for PC2 pin - Fuel Level
    ADC1->CR2 = 0;//ADC will go to power mode
    ADC1->SQR3 |= (0xC<<0);
    ADC1->SQR1 = 0;//1st conversion
    ADC1->CR2 |= 1; //Enable ADC1
    //ADC end


    //tim2 delay start

    RCC->APB1ENR |=(1<<0);//Enable APB1 bus for timer2
    TIM2->PSC = 16000;
    TIM2->ARR = 500;
    TIM2->CNT = 0;
    TIM2->CR1 = 1;
    //tim2 delay end



    //PWM start

    RCC->APB1ENR |= (1<<1); //Enable APB1 bus for timer3
    GPIOC->MODER |= (2<<12); //Set alternate function mode (10) AT PC6 pin - LED1 - Headlight
    GPIOC->AFR[0] = (2<<24); //AFRL is used to set alternate function mode in pin6
    TIM3->PSC = 0;
    TIM3->CNT = 0;
    TIM3->CCMR1 |= (1<<3); //To enable preload for output compare
    TIM3->CCMR1 |=(6<<4); //PWM mode upcounting (110)<<4
    TIM3->CCER |= (3<<0); //Enable capture and compare
    TIM3->CR1 |= (1<<0); //Enable counter
    //PWM end



    GPIOB->MODER |= (1<<30);
    GPIOB->MODER &= ~(1<<31);//Set output mode for PB15 pin - LED3 - Right Indicator
    GPIOB->MODER |= (1<<26);
    GPIOB->MODER &= ~(1<<27);//Set output mode for PB13 pin - LED4 - ignition
    GPIOB->MODER |= (1<<28);
    GPIOB->MODER &= ~(1<<29);//Set output mode for PB14 pin - LED4 - Left indicator
    GPIOC->MODER |= (1<<18);
    GPIOC->MODER &= ~(1<<19); //Set output mode for PC9 pin - Buzzer



    GPIOB->MODER &= ~(3<<14);//Set input mode for PB7 pin - Switch 1 - Headlight
    GPIOB->MODER &= ~(3<<6);//Set input mode for PB3 pin - Switch 2 - Right indicator
    GPIOB->MODER &= ~(3<<8);//Set input mode for PB4 pin - Switch 3 - Left indicator
    GPIOA->MODER &= ~(3<<30);//Set input mode for PA15 pin - Switch 4 - Ignition


    GPIOB->MODER |= (1<<30);
    GPIOB->MODER &= ~(1<<31);//Set output mode for PB15 pin - LED3 - Right Indicator
    GPIOB->MODER |= (1<<26);
    GPIOB->MODER &= ~(1<<27);//Set output mode for PB13 pin - LED4 - ignition
    GPIOB->MODER |= (1<<28);
    GPIOB->MODER &= ~(1<<29);//Set output mode for PB14 pin - LED4 - Left indicator
    GPIOC->MODER |= (1<<18);
    GPIOC->MODER &= ~(1<<19); //Set output mode for PC9 pin - Buzzer


    GPIOB->MODER &= ~(3<<14);//Set input mode for PB7 pin - Switch 1 - Headlight
    GPIOB->MODER &= ~(3<<6);//Set input mode for PB3 pin - Switch 2 - Right indicator
    GPIOB->MODER &= ~(3<<8);//Set input mode for PB4 pin - Switch 3 - Left indicator
    GPIOA->MODER &= ~(3<<30);//Set input mode for PA15 pin - Switch 4 - Ignition



    //PA15,PB3,PB4,PB7 as external interrupt sources

    SYSCFG->EXTICR[0] |= (1<<12);  //PB3 //IGNITION

    EXTI->RTSR |= (1<<3);

    EXTI->IMR |= (1<<3);

    NVIC_SetPriority(EXTI3_IRQn,1);

    NVIC_EnableIRQ(EXTI3_IRQn);

    SYSCFG->EXTICR[1] |= (1<<0); //PB4

    EXTI->RTSR |= (1<<4);

    EXTI->IMR |= (1<<4);

    NVIC_SetPriority(EXTI4_IRQn,1);

    NVIC_EnableIRQ(EXTI4_IRQn);

    SYSCFG->EXTICR[1] |= (1<<12);//PB7

    EXTI->RTSR |= (1<<7);

    EXTI->IMR |= (1<<7);

    NVIC_SetPriority(EXTI9_5_IRQn,1);

    NVIC_EnableIRQ(EXTI9_5_IRQn);



    //SYSCFG->EXTICR[3] |= 0; //PA15

    EXTI->RTSR |= (1<<15);

    EXTI->IMR |= (1<<15);

    NVIC_SetPriority(EXTI15_10_IRQn,1);

    NVIC_EnableIRQ(EXTI15_10_IRQn);

    GPIOB->ODR |= (1<<15);

    GPIOB->ODR |= (1<<14);

    GPIOB->ODR |= (1<<13);

    //GPIOC->ODR |= (1<<6);//initially switch OFF all LEDs

    GPIOC->ODR &= ~(1<<9);//Buzzer off initially

}



void delay_ms_timer2(uint32_t num)

{

    uint32_t i;

    for(i=0;i<num;i++)

    {

        while(!(TIM2->SR & (1<<0))){}

        TIM2->SR &= ~(1<<0);

    }

}



void tim3_pc6_set_dutycycle(uint32_t freq, uint32_t duty_cycle, uint8_t channel)

{

    TIM3->ARR = ((16000000/freq)); //COUNTER RELOADS AFTER THIS VALUE

    TIM3->CCR1 = ((duty_cycle*(TIM3->ARR))/100); //COUNTER CAPTURES AFTER THIS VALUE... TILL CCR1, IT IS ON PERIOD

}



void USART3_init (void)

{

    RCC->AHB1ENR |= (1<<2);         // Enable GPIOC clock

    RCC->APB1ENR |= (1<<18);        //Enable USART3 clock



    //PC10 is the TX PIN for USART3

   GPIOC->MODER &=~(3<<20);         //PC10 cleared  bit 21,20       --|     making into Alternate functioning

   GPIOC->MODER |=(1<<21);          //PC10 in AFR mode, set bit 21  --|

   GPIOC->AFR[1] &= ~(0XF<<8);      // AFRH since pin10, Clearing the corresponding bits-Bit 11 10 9 8  --| setting AFR to uart 3

   GPIOC->AFR[1] |= (7<<8);         //AF7(0111) -Setting bits 10 9 8                                    --|



   //PC11 is the RX PIN for USART3

   GPIOC->MODER &=~(3<<22);         //PC11, cleared  bit 23,22

   GPIOC->MODER |=(1<<23);          //PC11 in AFR mode, set bit 23, AF=10

   GPIOC->AFR[1] &= ~(0XF<<12);     // AFRH since pin11, Clearing the corresponding bits-Bit 15 14 13 12

   GPIOC->AFR[1] |= (7<<12);        //AF7(0111) -Setting bits 14 13 12



   //USART3 Settings

    USART3->BRR = 0x0683;           // 9600 baud @ 16 MHz

    USART3->CR1 |= (0XC<<0);        //Enable RE and TE bits -1100 -bit 3,2

    USART3->CR2 =0;                 // 1 stop bit(00)- Bits 13 12 corresponding to number of stop bits

    USART3->CR3 = 0;                // Default settings

    USART3->CR1 |= (1<<13);         //USART3 Enable

}





void USART3_write (uint8_t ch)

{

    //Bit 7 -TXEThis bit is set by hardware when the content of the TDR register has been transferred into

    //the shift register. An interrupt is generated if the TXEIE bit =1 in the USART_CR1 register

    //USART3->SR;

	  if (!(USART3->SR & (1<<7))) {}   // wait until Tx buffer empty

	    USART3->DR = (ch & 0xFF);           //writing to DR Register
}



uint8_t USART3_read(void)

{

    //USART3->SR;
	   if (!(USART3->SR &(1<<5))) {}   // wait until char arrives,

	    return USART3->DR;

}
