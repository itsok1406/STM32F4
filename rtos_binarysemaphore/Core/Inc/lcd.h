/*
 * lcdheader.h
 *
 *  Created on: Aug 2, 2023
 *      Author: sarun
 */

#ifndef LCD_H_
#define LCD_H_


void lcdDelay_us(uint16_t delayus);
void lcdCommand(uint8_t command);
void lcdData(uint8_t data);
void lcdInitialize();
void lcdSetCursor(uint8_t row, uint8_t position);
void lcdString(char *message);
void lcdPrintNumber(uint32_t number, uint8_t resolution);


#endif /* LCD_H_ */
