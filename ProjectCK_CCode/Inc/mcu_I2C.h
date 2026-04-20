/*
 * mcu_I2C.h
 *
 *  Created on: Apr 16, 2026
 *      Author: vuxua
 */

#ifndef MCU_I2C_H_
#define MCU_I2C_H_

typedef struct
{
	unsigned char mode;
	// mode = 0 --> Standard mode
	// mode = 1 --> Fast mode
	unsigned int clock; // gia tri tan so cua ABP1 (max 36MHz)
	unsigned char address;
}I2C_Config;
void I2C_Init(I2C_Config *tmp);
unsigned char Master_Transmit(unsigned char data);
unsigned char Master_Recieve(unsigned char address);
#endif /* MCU_I2C_H_ */
