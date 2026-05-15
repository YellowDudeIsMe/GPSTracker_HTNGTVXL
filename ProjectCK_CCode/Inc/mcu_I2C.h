/*
 * mcu_I2C.h
 *
 *  Created on: Apr 16, 2026
 *      Author: vuxua
 */

#ifndef MCU_I2C_H_
#define MCU_I2C_H_

//extern unsigned char address_slave;
typedef enum {
	I2C_StandardMode = 0U,
	I2C_FastMode = 1U
}I2C_Mode;
typedef enum {
	I2C_Master = 0U,
	I2C_Slave = 1U
}I2C_Role;
typedef struct
{
	I2C_Mode mode;
	// mode = 0 --> Standard mode
	// mode = 1 --> Fast mode
	unsigned int clock; // gia tri tan so cua ABP1 (max 36MHz)
	unsigned char address;
}I2C_Config;
void I2C_Bus_Recovery(void);
void I2C_Init(I2C_Config *tmp);
unsigned char Master_Transmit(unsigned char address_slave, unsigned char adr_reg, unsigned char data);
unsigned char Master_Receive(unsigned char address_slave, unsigned char address_register, unsigned char *read_buffer, unsigned int size);
#endif /* MCU_I2C_H_ */
