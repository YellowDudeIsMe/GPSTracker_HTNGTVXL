/*
 * mcu_uart.c
 *
 *  Created on: Apr 13, 2026
 *      Author: Duy
 */

#include "mcu_uart.h"

void UART_Init(UART_Config *tmp) {
	unsigned int baseAddress = tmp->baseAddress;
	UART_Flag flags = tmp->flags;
	UART_StopBit stopBit = tmp->stopBit;
	unsigned int baudrate = tmp->baudrate;

	float USARTDIV_Raw;
	unsigned int USARTDIV_Mantissa, USARTDIV_Fraction;

	switch (baseAddress) {
		case USART1_BASE:
			SET_BIT(RCC_APB2ENR, 14);
			break;
		case USART2_BASE:
			SET_BIT(RCC_APB1ENR, 17);
			break;
		case USART3_BASE:
			SET_BIT(RCC_APB1ENR, 18);
			break;
		case UART4_BASE:
			SET_BIT(RCC_APB1ENR, 19);
			break;
		case UART5_BASE:
			SET_BIT(RCC_APB1ENR, 20);
			break;
		default:
			return;
	}

	if (baseAddress == USART1_BASE) SET_BIT(RCC_APB2ENR, 14);
	else SET_BIT(RCC_APB1ENR) // set CLK


	SET_BIT(USART_CR1(baseAddress), 13);  // enable USART1

	// Configure the pins for communication
	USART_SR(baseAddress)

	// Configure the dataframe
	if (flags & UART_HAS_PARITY_BIT) {
		if (flags & UART_IS_ODD_PARITY) {
			SET_BIT(USART1_CR1, 9);
		}
	}

	if (flags & UART_WORD_LENGTH_IS_9) {
		SET_BIT(USART1_CR1, 12);
	}

	// Configure the length of stop bits
	MODIFY_FIELD(USART1_CR2, 12, 13, (int) stopBit);

	// Configure the baud rate
	// by default, fCLK of USART1 is 8MHz

	// Use the formula baudrate = fCLK / (16 * USARTDIV), or with substitution, baudrate = 500kHz / USARTDIV
	USARTDIV_Raw = 500000.0 / (float) baudrate;
	USARTDIV_Mantissa = (unsigned int) USARTDIV_Raw;
	USARTDIV_Fraction = (unsigned int)((USARTDIV_RAW - (float) USARTDIV) * 16.0 + 0.5);

	MODIFY_FIELD(USART1_BRR, 0, 3, USARTDIV_Fraction);
	MODIFY_FIELD(USART1_BRR, 4, 15, USARTDIV_Mantissa);
}

void UART_Transmit_Byte(unsigned char data) {
	while (GET_BIT(USART1_SR, 7) == 0);

	SET_BIT(USART_DR, 0, 7, data);

	while (GET_BIT(USART1_SR, 7) == 0);
}

unsigned char UART_Receive_Byte() {
	while (GET_BIT(USART1_SR, 5) == 0);

	return READ_FIELD(USART1_DR, 0, 7);
}

void UART_Transmit_Buffer(unsigned char *data, unsigned int len) {
	while (len--) UART_Transmit_Byte(*data++);
}

void UART_Receive_Buffer(unsigned char *buffer, unsigned int len) {
	while (len--) *buffer++ = UART_Receive_Byte();
}
