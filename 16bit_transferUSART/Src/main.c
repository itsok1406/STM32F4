#include "stm32f405xx.h"

// USART3_TX PC10[51]
// USART3_RX PC11[52]

uint8_t read_Ch;
uint16_t data, received_data;

void USART3_init(void);
void USART3_write(uint8_t);
uint8_t USART3_read(void);
void delayMs(int);

/*----------------------------------------------------------------------------
  MAIN function
*----------------------------------------------------------------------------*/
int main (void) {
    USART3_init();          /* initialize USART3 */
    while(1) {
        data = 0x1234;
        uint8_t compressed_data = compress_16bit_to_8bit_lsb(data);
        USART3_write(compressed_data);
        delayMs(1000);
        received_data = decompress_8bit_to_16bit_lsb(USART3_read());
    }
}

/*----------------------------------------------------------------------------
  Initialize UART pins, Baudrate
*----------------------------------------------------------------------------*/
void USART3_init (void) {
    RCC->AHB1ENR |= (1<<2);         // Enable GPIOC clock
    RCC->APB1ENR |= (1<<18);       //Enable USART3 clock

    //PC10 is the TX PIN for USART3
    GPIOC->MODER &=~(3<<20); //PC10 cleared  bit 21,20
    GPIOC->MODER |=(1<<21); //PC10 in AFR mode, set bit 21
    GPIOC->AFR[1] &= ~(0XF<<8);// AFRH since pin10, Clearing the corresponding bits-Bit 11 10 9 8
    GPIOC->AFR[1] |= (7<<8);   //AF7(0111) -Setting bits 10 9 8

    //PC11 is the RX PIN for USART3
    GPIOC->MODER &=~(3<<22); //PC11, cleared  bit 23,22
    GPIOC->MODER |=(1<<23); //PC11 in AFR mode, set bit 23, AF=10
    GPIOC->AFR[1] &= ~(0XF<<12);// AFRH since pin11, Clearing the corresponding bits-Bit 15 14 13 12
    GPIOC->AFR[1] |= (7<<12);   //AF7(0111) -Setting bits 14 13 12

    //USART3 Settings
    USART3->BRR = 0x0683;// 9600 baud @ 16 MHz
    USART3->CR1 |= (0XC<<0);//Enable RE and TE bits - 1100 -bit 3,2
    USART3->CR2 =0;     // 1 stop bit(00)- Bits 13 12 corresponding to number of stop bits
    USART3->CR3 = 0;       // Default settings
    USART3->CR1 |= (1<<13);      //USART3 Enable
}

/* Write a character to USART3 */
void USART3_write (uint8_t ch) {
    while (!(USART3->SR & (1<<7))) {}   // wait until Tx buffer empty
    USART3->DR = (ch & 0xFF);
}

/* Read a character from UART3 */
uint8_t USART3_read(void) {
    while (!(USART3->SR &(1<<5))) {}   // wait until char arrives
    return USART3->DR;
}

/* Compress 16-bit value to 8-bit LSB */
uint8_t compress
