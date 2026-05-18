/*
 * mcu_uart.c
 *
 *  Created on: Apr 13, 2026
 *      Author: Duy
 */

#include "mcu_uart.h"
#include "sim_a7680c.h"

UART_IT_Config UART_IT_Tx[3];
UART_IT_Config UART_IT_Rx[3];

void UART_Init(UART_Config *tmp) {
	unsigned int baseAddress = tmp->baseAddress;
	UART_Flag flags = tmp->flags;
	UART_StopBit stopBit = tmp->stopBit;
	unsigned int baudrate = tmp->baudrate;

	float USARTDIV_Raw;
	unsigned int USARTDIV_Mantissa, USARTDIV_Fraction;

	// Turn on the clock bit and config the GPIO
	switch (baseAddress) {
		case USART1_BASE:
			SET_BIT(RCC_APB2ENR, 14);
			SET_BIT(RCC_APB2ENR, 2);
			MODIFY_FIELD(GPIO_CRH(GPIOA_BASE), 4, 7, 0b1010);
			MODIFY_FIELD(GPIO_CRH(GPIOA_BASE), 8, 11, 0b1000);
			GPIO_BSRR(GPIOA_BASE) = 1U << 10;
			break;
		case USART2_BASE:
			SET_BIT(RCC_APB1ENR, 17);
			SET_BIT(RCC_APB2ENR, 2);
			MODIFY_FIELD(GPIO_CRL(GPIOA_BASE), 8, 11, 0b1010);
			MODIFY_FIELD(GPIO_CRL(GPIOA_BASE), 12, 15, 0b1000);
			GPIO_BSRR(GPIOA_BASE) = 1U << 3;
			break;
		case USART3_BASE:
			SET_BIT(RCC_APB1ENR, 18);
			SET_BIT(RCC_APB2ENR, 3);
			MODIFY_FIELD(GPIO_CRH(GPIOB_BASE), 8, 11, 0b1010);
			MODIFY_FIELD(GPIO_CRH(GPIOB_BASE), 12, 15, 0b1000);
			GPIO_BSRR(GPIOB_BASE) = 1U << 11;
			break;
		default:
			return;
	}

	SET_BIT(USART_CR1(baseAddress), 13);  // enable USART
	SET_BITS(USART_CR1(baseAddress), 2, 3); // enable Rx and Tx

	// Configure the dataframe
	if (flags & UART_HAS_PARITY_BIT) {
		if (flags & UART_IS_ODD_PARITY) {
			SET_BIT(USART_CR1(baseAddress), 9);
		}
	}

	if (flags & UART_WORD_LENGTH_IS_9) {
		SET_BIT(USART_CR1(baseAddress), 12);
	}

	// Configure the length of stop bits
	MODIFY_FIELD(USART_CR2(baseAddress), 12, 13, (int) stopBit);

	// Configure the baud rate
	// by default, fCLK of USART1 is 8MHz

	// Use the formula baudrate = fCLK / (16 * USARTDIV), or with substitution, baudrate = 500kHz / USARTDIV
	USARTDIV_Raw = 500000.0 / (float) baudrate;
	USARTDIV_Mantissa = (unsigned int) USARTDIV_Raw;
	USARTDIV_Fraction = (unsigned int)((USARTDIV_Raw - (float) USARTDIV_Mantissa) * 16.0 + 0.5);

	MODIFY_FIELD(USART_BRR(baseAddress), 0, 3, USARTDIV_Fraction);
	MODIFY_FIELD(USART_BRR(baseAddress), 4, 15, USARTDIV_Mantissa);
}

void UART_Interrupt_Config(UART_Config *tmp) {
	unsigned int baseAddress = tmp->baseAddress;
//	UART_Flag flags = tmp->flags;
//	UART_StopBit stopBit = tmp->stopBit;
//	unsigned int baudrate = tmp->baudrate;

	switch (baseAddress) {
		case USART1_BASE:
			NVIC_EnableIRQ(USART1);
			break;
		case USART2_BASE:
			NVIC_EnableIRQ(USART2);
			break;
		case USART3_BASE:
			NVIC_EnableIRQ(USART3);
			break;
		default:
			return;
	}
}

void UART_Transmit_Byte(UART_Config *tmp, unsigned char data) {
	unsigned int baseAddress = tmp->baseAddress;

	while (GET_BIT(USART_SR(baseAddress), 7) == 0);

	USART_DR(baseAddress) = data;

	while (GET_BIT(USART_SR(baseAddress), 6) == 0);
}

unsigned char UART_Receive_Byte(UART_Config *tmp) {
	unsigned int baseAddress = tmp->baseAddress;

	// Clear ORE by reading SR (already done by GET_BIT) and then reading DR
	if (GET_BIT(USART_SR(baseAddress), 3)) return READ_FIELD(USART_DR(baseAddress), 0, 7);

	while (GET_BIT(USART_SR(baseAddress), 5) == 0);

	return READ_FIELD(USART_DR(baseAddress), 0, 7);
}

void UART_Transmit_Buffer(UART_Config *tmp, unsigned char *data, unsigned int len, unsigned char endIndicator) {
	if (len == 0) return;
	do {
		UART_Transmit_Byte(tmp, *data);
	} while (--len && *data++ != endIndicator);
}

unsigned char* UART_Receive_Buffer(UART_Config *tmp, unsigned char *buffer, unsigned int len, unsigned char endIndicator) {
	if (len == 0) return buffer;
	do {
		*buffer = UART_Receive_Byte(tmp);
	} while (--len && *buffer++ != endIndicator);

	return buffer;
}
/*unsigned char* UART_Receive_SIM_Buffer(UART_Config *tmp, unsigned char *buffer, unsigned int len, unsigned int timeout) {
	unsigned int index = 0;
	unsigned int time_count = 0;
	unsigned char rx_byte; // Thêm biến tạm để chứa byte đọc được

	if (len == 0) return buffer;
	do {
		if(GET_BIT(USART_SR(tmp->baseAddress), 5) != 0)
		{
			rx_byte = UART_Receive_Byte(tmp);

						// =======================================================
						// BỘ LỌC VÀNG: Từ chối lưu byte nhiễu (0x00) và rác (0xFF)
						// =======================================================
						if(rx_byte != 0x00 && rx_byte != 0xFF) {
							buffer[index++] = rx_byte;
						}
						time_count = 0;
		}
		else
		{
			Delay_ms(1);
			time_count++;
		}
	} while (index < len && time_count < timeout);
	if (index < len) {
			buffer[index] = '\0';
		} else {
			buffer[len - 1] = '\0'; // Chống tràn
		}


	return buffer;
}*/
unsigned char* UART_Receive_SIM_Buffer(UART_Config *tmp, unsigned char *buffer, unsigned int len, unsigned int timeout_ms) {
	unsigned int index = 0;

	// Dựa vào hàm Delay_ms của ông: 1ms = 1600 vòng lặp nop
	// Ta quy đổi timeout (ms) ra tổng số vòng lặp
	unsigned long max_loops = timeout_ms * 1600;
	unsigned long current_loop = 0;

	if (len == 0) return buffer;

	do {
		// Nếu có dữ liệu tới (Cờ RXNE = 1)
		if(GET_BIT(USART_SR(tmp->baseAddress), 5) != 0)
		{
			buffer[index++] = UART_Receive_Byte(tmp);
			current_loop = 0; // Hốt được 1 byte thì reset lại đồng hồ đếm
		}
		else
		{
			// KHÔNG BAO GIỜ DÙNG Delay_ms() Ở ĐÂY NỮA!
			// Chỉ tăng biến đếm và nghỉ 1 nhịp siêu nhỏ (1/1600 ms)
			current_loop++;
			asm("nop");
		}
	} while (index < len && current_loop < max_loops);

	// Chốt chuỗi
	if (index < len) {
		buffer[index] = '\0';
	} else {
		buffer[len - 1] = '\0'; // Chống tràn
	}

	return buffer;
}
void UART_Print_String(UART_Config *tmp, char *str) {
    // Cứ in liên tục cho đến khi đụng ký tự chốt '\0' mà hàm Receive đã chèn
    while (*str != '\0') {
        UART_Transmit_Byte(tmp, (unsigned char)*str);
        str++;
    }
}

void UART_Transmit_Buffer_IT(UART_Config *tmp, unsigned char *data, unsigned int len, unsigned char endIndicator) {
	// Remember to write the corresponding handler

	unsigned int baseAddress = tmp->baseAddress;

	const unsigned long int baseAddressArr[3] = {USART1_BASE, USART2_BASE, USART3_BASE};
	char i;

	for (i = 0; i < 3; i++) {
		if (baseAddress == baseAddressArr[i]) {
			UART_IT_Tx[i].data = data;
			UART_IT_Tx[i].len = len;
			UART_IT_Tx[i].endIndicator = endIndicator;

			// Start the chain reaction
			USART_DR(baseAddress) = *(UART_IT_Tx[i].data);

			SET_BIT(USART_CR1(baseAddress), 7);
		}
	}
}

void UART_Receive_Buffer_IT(UART_Config *tmp, unsigned char *buffer, unsigned int len, unsigned char endIndicator) {
	// Remember to write the corresponding handler

	unsigned int baseAddress = tmp->baseAddress;

	const unsigned long int baseAddressArr[3] = {USART1_BASE, USART2_BASE, USART3_BASE};
	char i;

	for (i = 0; i < 3; i++) {


		if (baseAddress == baseAddressArr[i]) {
			UART_IT_Rx[i].data = buffer;
			UART_IT_Rx[i].len = len;
			UART_IT_Rx[i].endIndicator = endIndicator;
		}
	}

	SET_BIT(USART_CR1(baseAddress), 5);
}
