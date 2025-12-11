#include "stm32f405xx.h"
uint16_t adcBuffer[2]={0}; // Buffer to store ADC data for two channels
uint16_t digitalout;
uint16_t channel1Data=0,channel2Data=0;
int main(void) {
    /* Initialization code for GPIO, ADC, and DMA */
    // Enable clocks for GPIOC, ADC1, and DMA2
    RCC->AHB1ENR |= (1 << 2);   // GPIOC
    RCC->APB2ENR |= (1 << 8);   // ADC1
    RCC->AHB1ENR |= (1 << 22);  // DMA2
    // Configure PC6 as output for LED
    GPIOC->MODER &= ~(3 << 12);    // Clear pin mode for PC6 LED
    GPIOC->MODER |= (1 << 12);    // Set pin to output mode -01 set bit 12
    // Configure PC2 and PC1 as Analog Inputs
    GPIOC->MODER &= ~(3 << 4);    // Clear pin mode PC2 POT
    GPIOC->MODER |= (3 << 4);    // Set pin to ANALOG mode -11
    GPIOC->MODER &= ~(3 << 2);    // Clear pin mode PC1 POT
    GPIOC->MODER |= (3 << 2);    // Set pin to ANALOG mode -11
    // Setup ADC1
    RCC->APB2ENR |= (1 << 8);     // Enable ADC1 clock
    ADC1->CR2 = 0;              // Disable ADC1 for configuration
    // ADC regular sequence register 3
    ADC1->SQR3 |= (0xC << 0);  // Conversion sequence starts at ch 1
    // ADC regular sequence register 2
    ADC1->SQR3 |= (0xB << 5);  // Conversion sequence continues at ch 2
    // SQR1 is 0010: 2 conversions
    ADC1->SQR1 = (1 << 20);    // Conversion sequence length is 2
    ADC1->CR2 |= (3<<0);                 // Enable ADC1
    ADC1->CR1 |= (1 << 8);        //scan mode
    // ADC Configuration
    ADC1->CR2 |= (3 << 8);  // Enable DMA mode for ADC

    // DMA Configuration
    DMA2_Stream0->CR = 0;                 // Disable DMA2 Stream 0 for configuration
    DMA2_Stream0->CR &=~ (7<<25);                 // Enable the channel 0
    DMA2_Stream0->CR|=(1<<11);                   //enable half word-16 bit FOR PERIPHERAL
    DMA2_Stream0->CR&=~(1<<12);
    DMA2_Stream0->CR|=(1<<13);                   //enable half word-16 bit FOR MEMORY
    DMA2_Stream0->CR&=~(1<<14);
    DMA2_Stream0->PAR = (uint32_t)(&(ADC1->DR));  // Set the peripheral address to ADC1 DR
    DMA2_Stream0->M0AR = (uint32_t)(&adcBuffer);   // Set the memory address for DMA transfer
    DMA2_Stream0->NDTR = 2;  // Number of data items to transfer (2 channels)
    DMA2_Stream0->CR &= ~(3<<6);  // Clear the Direction bits (peripheral to Memory mode)
    DMA2_Stream0->CR |= (1 << 10);        // Increment memory address after each transfer
    DMA2_Stream0->CR |= (1 << 8);        // Enable circular mode
    DMA2_Stream0->CR |= (1 << 0);  // Enable DMA2 Stream 0
    // Enable ADC and start the conversion

    while (1)
    {
    	ADC1->CR2 |= (1<<30);// start conversion
    while (!(ADC1->SR &2)) {}// Start a new ADC conversion
        // Wait for DMA transfer to complete
        while (!(DMA2->LISR & (1 << 5))) {}
        // Clear the DMA transfer complete flag
        DMA2->LIFCR |= (1 << 5);
        // Access the ADC data from the buffer
        channel1Data = adcBuffer[0];
        channel2Data = adcBuffer[1];
        digitalout = ADC1->DR;  // Read conversion result from DR (optional, depends on your application)
        // Your application code here, use channel1Data and channel2Data as needed
    }
}
