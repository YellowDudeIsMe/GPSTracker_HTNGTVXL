/*
 * sim_a7680c.c
 *
 *  Created on: Apr 28, 2026
 *      Author: vuxua
 */

#include "sim_a7680c.h"
#include "mcu_uart.h"
#include "cstring_helper.h"

#define OK 0
#define STD "0934906182"
void Delay_ms(unsigned long ms)
{
    for (unsigned long i = 0; i < ms * 8000; i++)
    {
        asm("nop");
    }
}

char clear_mem(char *buffer)
{
	for(int i = 0; i < 50; i++)
	{
		buffer[i] = 0;
	}
	return 0;
}
char* my_sprintf(char *buffer, char *format)
{
	clear_mem(buffer);
	for(unsigned int i = 0; i < str_len(format); i++)
	{
		buffer[i] = format[i];
	}
	return buffer;
}
UART_Config uart1 = {
    .baseAddress = USART1_BASE,
    .flags = UART_DEFAULT,
    .stopBit = UART_1_0_STOP_BIT,
    .baudrate = 9600
};

UART_Config uart2 = {
    .baseAddress = USART2_BASE,
    .flags = UART_DEFAULT,
    .stopBit = UART_1_0_STOP_BIT,
    .baudrate = 9600
};

unsigned char SIM_Init(void)
{
	char cmd[50] = {0};
	char msg[50] = {0};
	char buf[50] = {0};

	my_sprintf(cmd, "AT\r\n");
	do
	{
		clear_mem(buf);
		UART_Transmit_Buffer(&uart1, (unsigned char *)cmd, str_len(cmd), '\n');
		UART_Receive_Buffer(&uart1, (unsigned char *)buf, 30, 'K');
		Delay_ms(1000);
	}while(!strstr(buf,"OK"));

	my_sprintf(cmd, "ATE0\r\n");
	UART_Transmit_Buffer(&uart1, (unsigned char *)cmd, str_len(cmd),'\n');
	UART_Receive_Buffer(&uart1, (unsigned char *)buf, 30, 'K');
	Delay_ms(1000);
	while(!strstr(buf, "OK"));
	clear_mem(buf);
	my_sprintf(cmd, "AT+CFUN=1\r\n");
	UART_Transmit_Buffer(&uart1, (unsigned char *)cmd, str_len(cmd),'\n');
	UART_Receive_Buffer(&uart1, (unsigned char *)buf, 30, 'K');
	my_sprintf(msg, "Waiting 10 seconds to connection!!!");
	UART_Transmit_Buffer(&uart2, (unsigned char *)msg, str_len(msg),'\n');
	Delay_ms(10000);

	if(strstr(buf, "ERROR"))
	{
		my_sprintf(msg, "Connect Failure!!!");
		UART_Transmit_Buffer(&uart2, (unsigned char *)msg, str_len(msg),'\n');
		clear_mem(buf);
	}
	else
	{
		my_sprintf(msg, "Connect Success!!!");
		UART_Transmit_Buffer(&uart2, (unsigned char *)msg, str_len(msg),'\n');
		clear_mem(buf);
	}
return 0;
}

unsigned char Send_Command(unsigned char *cmd, unsigned int size);
unsigned char SIM_Check_NetWork(void)
{
	char cmd[30] = {0};
	char msg[30] = {0};
	char buf[30] = {0};
	my_sprintf(cmd, "AT+CPIN?\r\n");
	UART_Transmit_Buffer(&uart1, (unsigned char *)cmd, str_len(cmd), '\n');
	UART_Receive_Buffer(&uart1, (unsigned char *)buf, 30, '\n');
	Delay_ms(5000);
	if(strstr(buf, "READY"))
	{
		my_sprintf(msg, "SIM READY!");
		UART_Transmit_Buffer(&uart2, (unsigned char *)msg, str_len(msg),'!');
		clear_mem(buf);
	}

	my_sprintf(cmd, "AT+CSQ\r\n");
	UART_Transmit_Buffer(&uart1, (unsigned char *)cmd, str_len(cmd), '\n');
	UART_Receive_Buffer(&uart1, (unsigned char *)buf, 30, '\n');
	Delay_ms(2000);
	my_sprintf(msg, "Signal Quality!");
	UART_Transmit_Buffer(&uart2, (unsigned char *)msg, str_len(msg),'!');

	my_sprintf(msg, buf);
	UART_Transmit_Buffer(&uart2, (unsigned char *)msg, str_len(msg),'\n');
	clear_mem(buf);
	do
	{
		my_sprintf(cmd, "AT+CREG?\r\n");
		UART_Transmit_Buffer(&uart1, (unsigned char *)cmd, str_len(cmd), '\n');
		UART_Receive_Buffer(&uart1, (unsigned char *)buf, 30, '\n');
		Delay_ms(2000);

	}while(!strstr(buf, "0,1"));
	clear_mem(buf);
	return 0;

}
unsigned char SIM_SMS_Mode(void)
{
	char cmd[30] = {0};
	char msg[30] = {0};
	char buf[30] = {0};
	my_sprintf(cmd, "AT+CMGF=1\r\n");
	UART_Transmit_Buffer(&uart1, (unsigned char *)cmd, str_len(cmd), '\n');
	UART_Receive_Buffer(&uart1, (unsigned char *)buf, 30, '\n');
	Delay_ms(2000);
	if(strstr(buf, "OK"))
	{
		my_sprintf(msg, "SIM IN TEXT MODE!");
		UART_Transmit_Buffer(&uart2, (unsigned char *)msg, str_len(msg),'!');
		clear_mem(buf);
	}
	my_sprintf(cmd, "AT+CSCS=\"GSM\"\r\n");
	UART_Transmit_Buffer(&uart1, (unsigned char *)cmd, str_len(cmd), '\n');
	UART_Receive_Buffer(&uart1, (unsigned char *)buf, 30, '\n');
	Delay_ms(2000);
	if(strstr(buf, "OK"))
	{
		my_sprintf(msg, "GSM!");
		UART_Transmit_Buffer(&uart2, (unsigned char *)msg, str_len(msg),'!');
		clear_mem(buf);
	}
	return 0;
}
unsigned char SIM_Send_SMS(unsigned char *phone, unsigned char *text)
{
	char cmd[30] = {0};
	char msg[30] = {0};
	char buf[30] = {0};
	my_sprintf(cmd, "AT+CMGS=\"0934906182\"\r\n");
	UART_Transmit_Buffer(&uart1, (unsigned char *)cmd, str_len(cmd), '\n');
	UART_Receive_Buffer(&uart1, (unsigned char *)buf, 30, '\n');
	Delay_ms(5000);
	if(strstr(buf, ">"))
	{
		my_sprintf(msg, "KET NOI TOI SDT THANH CONG!");
		UART_Transmit_Buffer(&uart2, (unsigned char *)msg, str_len(msg),'!');
		clear_mem(buf);
	}
	UART_Transmit_Buffer(&uart1, text, str_len(text), '\0');
	UART_Transmit_Byte(&uart1, 0x1A); //GỬI MÃ CHỐT 0x1A BẮT BUỘC
	Delay_ms(15000);

	return OK;
}
