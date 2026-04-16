/*
 * mcu_I2C1.c
 *
 *  Created on: Apr 16, 2026
 *      Author: vuxua
 */

#include "mcu_I2C.h"
#include "stm32f103c8t6_registers.h"
#include "stm32f103c8t6_macros.h"

// I2C1_CR1
#define ENABLE_I2C1 SET_BITS(I2C1_CR1, 0);
#define START SET_BITS(I2C1_CR1, 8);
#define STOP SET_BITS(I2C1_CR1, 9);
#define ENABLE_ACK SET_BITS(I2C1_CR1, 10);

// I2C1_CCR
#define DUTY GET_BIT(I2C1_CCR, 14);
#define SM 0 == GET_BIT(I2C1_CCR, 15);
#define FM 1 == GET_BIT(I2C1_CCR, 15);

// I2C1_SR1
#define SB 1 == GET_BIT(I2C1_SR1, 0);
#define ADDR GET_BIT(I2C1_SR1, 1);
#define BYTE_DONE 1 == GET_BIT(I2C1_SR1, 2);
#define Slave_Saw_STOP GET_BIT(I2C1_SR1, 4);
#define RNE 1 == GET_BIT(I2C1_SR1, 6);
#define TNE 0 == GET_BIT(I2C1_SR1, 7);
#define ACK 0 == GET_BIT(I2C1_SR1, 10);

#define DATA I2C1_DR // 8 byte

// I2C1_SR2
#define BUSY 1 == GET_BIT(I2C1_SR2, 1);
#define SLAVE_MODE 0 == GET_BIT(I2C1_SR2, 0);
#define MASTER_MODE 1 == GET_BIT(I2C1_SR2, 0);


void I2C1_Init(I2C_Config *tmp)
{
	SET_BITS(RCC_APB1ENR, 21);
	I2C1_CR2 |= (tmp->clock << 0); // gan gia tri tan so cua ABP1 vao CR2 laf 36MHz
	if(1 == tmp->mode) SET_BITS(I2C1_CR2, 15);

	else CLR_BITS(I2C1_CR2, 15);


}
