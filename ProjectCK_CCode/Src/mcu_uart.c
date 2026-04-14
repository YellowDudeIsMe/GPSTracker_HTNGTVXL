/*
 * mcu_uart.c
 *
 *  Created on: Apr 13, 2026
 *      Author: Duy
 */

#include "mcu_uart.h"

void UART_Init(UART_Config *tmp) {
	UART_Flag flags = tmp->flags;
	UART_StopBit stopBit = tmp->stopBit;
	unsigned int baudrate = tmp->baudrate;

	float USARTDIV_Raw;
	unsigned int USARTDIV_Mantissa, USARTDIV_Fraction;

	 SET_BIT(RCC_APB2ENR, 14); // set CLK
	 SET_BIT(USART1_CR1, 13);  // enable USART1

	 // Configure the pins for communication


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
