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
	unsigned int clock;
}I2C_Config;

void I2C_Init(I2C_Config *tmp);

#endif /* MCU_I2C_H_ */
