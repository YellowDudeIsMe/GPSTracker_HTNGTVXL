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
#define DISABLE_I2C1 CLR_BITS(I2C1_CR1, 0);
#define SEND_START SET_BITS(I2C1_CR1, 8);
#define SEND_STOP SET_BITS(I2C1_CR1, 9);
#define ENABLE_ACK SET_BITS(I2C1_CR1, 10);
#define DISABLE_ACK CLR_BITS(I2C1_CR1, 10);

// I2C1_SR1
#define GENERATED_START (1 == GET_BIT(I2C1_SR1, 0))
#define ADDR (GET_BIT(I2C1_SR1, 1))
#define BYTE_DONE (1 == GET_BIT(I2C1_SR1, 2))
#define Slave_Saw_STOP (GET_BIT(I2C1_SR1, 4))
#define RxNE (1 == GET_BIT(I2C1_SR1, 6))
#define TxE (0 == GET_BIT(I2C1_SR1, 7))
#define ACK (0 == GET_BIT(I2C1_SR1, 10))

#define DATA I2C1_DR // 8 byte

// I2C1_SR2
#define BUSY (1 == GET_BIT(I2C1_SR2, 1))
#define SLAVE_MODE (0 == GET_BIT(I2C1_SR2, 0))
#define MASTER_MODE (1 == GET_BIT(I2C1_SR2, 0))
#define TRA (GET_BIT(I2C1_SR2, 2))


// I2C1_CCR
#define I2C_STANDARD_MODE (CLR_BITS(I2C1_CCR, 15))
#define I2C_FAST_MODE SET_BITS(I2C1_CCR, 15);
#define STANDARD_MODE (0 == GET_BIT(I2C1_CCR, 15))
#define FAST_MODE (1 == GET_BIT(I2C1_CCR, 15))
#define DUTY (1 == GET_BIT(I2C1_CCR, 14)) //  chỉ giành cho FAST MODE
#define CCR_Value(REG32, DATA) ((REG32) |= ((DATA)<<0))
#define FPCLK1 8000000
#define F_SM 200000
#define F_FM 400000
#define RISE_TIME_SCL_SMODE 1/1000000 // 1000ns
#define RISE_TIME_SCL_FMODE 3/10000000 // 300ns

#define TRISE_SM(REG32,FREQUENCY) (I2C1_TRISE = (int)(((RISE_TIME_SCL_SMODE)/(1/FREQUENCY))+1))
#define TRISE_FM(REG32,FREQUENCY) (I2C1_TRISE = (int)(((RISE_TIME_SCL_FMODE)/(1/FREQUENCY))+1))

// chon dia chi neu chip la slave
#define ADDRESS_7bit(adresss)  (I2C1_OAR1 |= ((adresss) << 1))
#define ADDRESS_10bit(adresss) (I2C1_OAR1 |= ((adresss) << 0))
#define ADDMODE (GET_BIT(I2C1_OAR1, 15))



typedef struct
{
	unsigned char mode;
	// mode = 0 --> Standard mode
	// mode = 1 --> Fast mode
	unsigned int clock; // gia tri tan so cua ABP1 (max 36MHz)
	unsigned char adress;
}I2C_Config1;

void I2C1_Init(I2C_Config *tmp)
{
	unsigned long long freq = (tmp->clock)*10000000;
	SET_BITS(RCC_APB1ENR, 3,21);
	DISABLE_I2C1;
	I2C1_CR2 |= (tmp->clock << 0); // gan gia tri tan so cua ABP1 vao CR2 (max 36MHz)
	// Chon mode hoat dong cho master
	// mode = 0 --> Standard mode
	// mode = 1 --> Fast mode
	if(1 == tmp->mode) {I2C_FAST_MODE;}

	else {I2C_STANDARD_MODE;}

	if(FAST_MODE)
	{
	if(!DUTY) 	{CCR_Value(I2C1_CCR, (FPCLK1/(3*F_FM)));}
	else {CCR_Value(I2C1_CCR, (FPCLK1/(25*F_FM)));}
	TRISE_FM(I2C1_TRISE,freq);
	}
	else
	{
		CCR_Value(I2C1_CCR, (FPCLK1/(2*F_SM)));
		TRISE_SM(I2C1_TRISE,freq);
	}

if(0 != tmp->adress)
{
	CLR_BITS(GPIOB_CRL, 26,27,28,29,30,31);
	SET_BITS(GPIOB_CRL, 26,30);
	if(0 == ADDMODE) {ADDRESS_7bit(tmp->adress);}
	else {ADDRESS_10bit(tmp->adress);}
}
else
{
	CLR_BITS(GPIOB_CRL, 26,27,28,29,30,31);
	SET_BITS(GPIOB_CRL, 26,27,28,29,30,31);
}

ENABLE_I2C1;
}
unsigned char Master_Transmit(unsigned char data)
{
	while(BUSY) {;}
	if(!BUSY)
	SEND_START;

	if(!GENERATED_START) return 1;

	else if(!TxE) I2C1_DR = data;

	if(!ACK) return 2;
	else SEND_STOP;

	return 0;

}
unsigned char Master_Recieve(unsigned char address)
{
	unsigned char new_address = ((address<<1)|0);  // ghi 0 vao LSB để gửi data tới slave
	unsigned char read;
	while(BUSY) {;}
	if(!BUSY)
	SEND_START;

	if(!GENERATED_START) return 1;

	else if(!TxE) I2C1_DR = new_address;
	else ;

	new_address |= (1<<0); // ghi 1 vao LSB để đọc data từ slave
	if(!ACK) return 2;
	else if(!TxE && ACK){
		SEND_START;
		I2C1_DR = new_address;
	}
	else ;

	if(1 == ADDR)
		{DISABLE_ACK;
		read = ADDR; // doc SR1 de clear bit ADDR
		read = TRA; // doc SR2 de clear bit ADDR
		SEND_STOP;
		}
	return (unsigned char)I2C1_DR;

}
