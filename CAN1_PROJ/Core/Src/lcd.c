/*
 * lcd.c
 *
 *  Created on: Feb 27, 2024
 *      Author: sarun
 */



#include"stm32f4xx.h"


void lcdDelay_us(uint16_t delayus)
{
	for(uint16_t x=0; x < delayus; x++)
	{
		for(uint8_t y=0; y<16; y++);
	}

}

void lcdCommand(uint8_t command)
{
	GPIOB->ODR &= ~(0xF<<12);			// sending to PB12-PB15
	GPIOB->ODR |= ((command & 0xF0)<<8);
	GPIOA->ODR &= ~(1<<0);				//RS=0
	GPIOA->ODR |= (1<<1);				// EN =1
	if(command == 0x01 || command == 0x02)
	{
		lcdDelay_us(2000);
	}
	lcdDelay_us(100);						// delay
	GPIOA->ODR &= ~(1<<1);				// EN = 0
	lcdDelay_us(100);

	GPIOB->ODR &= ~(0xF<<12);			//sending data to PB12-PB15
	GPIOB->ODR |= ((command & 0x0F)<<12);
	GPIOA->ODR |= (1<<1);				//EN=1
	if(command == 0x01 || command == 0x02)
	{
		lcdDelay_us(2000);
	}
	lcdDelay_us(100);
	GPIOA->ODR &= ~(1<<1);				//EN=0
	lcdDelay_us(100);
}

void lcdData(uint8_t data)
{
	GPIOB->ODR &= ~(0xF<<12);
	GPIOB->ODR |= (data & 0xF0) << 8;	// sending to PB12-PB15
	GPIOA->ODR |= (1<<0);				// RS=1
	GPIOA->ODR |= (1<<1);				// EN=1
	lcdDelay_us(100);
	GPIOA->ODR &= ~(1<<1);				// EN=0
	lcdDelay_us(100);

	GPIOB->ODR &= ~(0xF<<12);			// masking lower 4-bit data
	GPIOB->ODR |= (data & 0x0F) << 12;	// sending to PB12-PB15
	GPIOA->ODR |= (1<<1);				// EN=1
	lcdDelay_us(100);
	GPIOA->ODR &= ~(1<<1);				// EN=0
	lcdDelay_us(100);
}

void lcdInitialize()
{
	RCC->AHB1ENR |= (1<<0)| (1<<1);		// Enable clock to Port B & Port A
	GPIOB->MODER &= ~(0xFF << 24);		// Enable as output
	GPIOA->MODER &= ~(0xF<<0);
	GPIOB->MODER |= (0x55<<24);
	GPIOA->MODER |= (0x5<<0);
	GPIOB->ODR |= (0xF<<12);
	lcdDelay_us(100);
	lcdCommand(0x28);		// enable 2 line 5x8 matrix
	lcdCommand(0x01);		//clear screen
	lcdCommand(0x0C);		// display on cursor off
	lcdCommand(0x06);		// increment cursor
	lcdDelay_us(1000);
}

void lcdSetCursor(uint8_t row, uint8_t position)
{
	uint8_t location=0;
	if(row==1)
	{
		location = (0x80) | (position & 0x0F);
		lcdCommand(location);
	}
	else
	{
		location = (0xC0) | (position & 0x0F);
		lcdCommand(location);
	}
}
void lcdString(char *message)
{
	while(*message)
	{
		lcdData(*message);
		message++;
	}
}

void lcdPrintNumber(uint32_t number, uint8_t resolution)
{
	uint32_t tempnum=0;
	char num[10]={};
	tempnum=number;
	for(uint8_t index = 0; index < resolution; index++)
	{
		num[index]= (tempnum%10) + '0';
		tempnum=tempnum/10;
	}
	for(uint8_t index = resolution; index > 0 ; index--)
	{
		lcdData(num[index - 1]);
	}
}
