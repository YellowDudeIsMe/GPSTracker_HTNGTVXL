/*
 * mcu_uart.h
 *
 *  Created on: Apr 13, 2026
 *      Author: Duy
 */

#ifndef MCU_UART_H_
#define MCU_UART_H_

#include "stm32f103c8t6_registers.h"
#include "stm32f103c8t6_macros.h"
#include "nvic.h"

typedef enum {
	UART_DEFAULT = 0,
	UART_HAS_PARITY_BIT = 1 << 0,
	UART_IS_ODD_PARITY = 1 << 1,
	UART_WORD_LENGTH_IS_9 = 1 << 2
} UART_Flag;

typedef enum {
	UART_1_0_STOP_BIT = 0,
	UART_0_5_STOP_BIT = 1,
	UART_2_0_STOP_BIT = 2,
	UART_1_5_STOP_BIT = 3
} UART_StopBit;

typedef struct {
	unsigned int baseAddress;
	UART_Flag flags;
	UART_StopBit stopBit;
	unsigned int baudrate;
} UART_Config;

typedef struct {
	unsigned char *data;
	unsigned char endIndicator;
	unsigned int len;
} UART_IT_Config;

void UART_Init(UART_Config *tmp);

void UART_Interrupt_Config(UART_Config *tmp);

void UART_Transmit_Byte(UART_Config *tmp, unsigned char data);
unsigned char UART_Receive_Byte(UART_Config *tmp);

void UART_Transmit_Buffer(UART_Config *tmp, unsigned char *data, unsigned int len, unsigned char endIndicator);
unsigned char* UART_Receive_Buffer(UART_Config *tmp, unsigned char *buffer, unsigned int len, unsigned char endIndicator);
void UART_Print_String(UART_Config *tmp, char *str);
void UART_Transmit_Buffer_IT(UART_Config *tmp, unsigned char *data, unsigned int len, unsigned char endIndicator);
void UART_Receive_Buffer_IT(UART_Config *tmp, unsigned char *buffer, unsigned int len, unsigned char endIndicator);

#endif /* MCU_UART_H_ */
