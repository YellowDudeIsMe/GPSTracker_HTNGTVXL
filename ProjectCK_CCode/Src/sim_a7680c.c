/*
 * sim_a7680c.c
 *
 *  Created on: Apr 28, 2026
 *      Author: vuxua
 */

#include "sim_a7680c.h"
#include "mcu_uart.h"
#include "cstring_helper.h"
#include "drv_imu.h"

#define OK 0x0U
#define ERROR 0xFFU
#define STD "0934906182"
#define my_sizeof(var) (unsigned int)((char *)(&(var) + 1) - (char *)(&(var)))

extern I2C_Config myI2C;
extern IMU_DataStruct myIMUData;

extern unsigned char raw_data[14];
extern short acc_x, acc_y, acc_z;
extern short gyro_x, gyro_y, gyro_z;
extern float angle_x, angle_y, angle_z;
extern float start_ms, end_ms, dt;
extern float acc;

extern unsigned char hasCollision;

void Delay_ms(unsigned long ms)
{
    for (unsigned long i = 0; i < ms * 1600; i++)
    {
        asm("nop");
    }
}

char clear_mem(char *buffer, unsigned int size)
{
	for(int i = 0; i < size; i++)
	{
		buffer[i] = 0;
	}
	return 0;
}
char* my_sprintf(char *buffer, unsigned int sizebuf, char *format)
{
	clear_mem(buffer, sizebuf);
	for(unsigned int i = 0; i < strlen(format); i++)
	{
		buffer[i] = format[i];
	}
	return buffer;
}
UART_Config uart1 = {
    .baseAddress = USART2_BASE,
    .flags = UART_DEFAULT,
    .stopBit = UART_1_0_STOP_BIT,
    .baudrate = 115200
};

UART_Config uart2 = {
    .baseAddress = USART3_BASE,
    .flags = UART_DEFAULT,
    .stopBit = UART_1_0_STOP_BIT,
    .baudrate = 115200
};

unsigned char SIM_Init(void)
{
	char cmd[50] = {0};
	char msg[50] = {0};
	char buf[50] = {0};

	my_sprintf(cmd,my_sizeof(cmd), "AT\r\n");
	do
	{
		clear_mem(buf, 50);
		UART_Transmit_Buffer(&uart1, (unsigned char *)cmd, strlen(cmd), '\n');
		UART_Receive_SIM_Buffer(&uart1, (unsigned char *)buf, 30, 1000);

		//Delay_ms(1000);
	}while(!strstr2(buf,"OK"));
	UART_Print_String(&uart2, buf); // In nguyên văn mảng buf
	UART_Transmit_Buffer(&uart2, (unsigned char *)"\r\n", 2, '\0');
do{
	clear_mem(buf, 50);
	my_sprintf(cmd,my_sizeof(cmd), "ATE1\r\n");
	UART_Transmit_Buffer(&uart1, (unsigned char *)cmd, strlen(cmd),'\n');
	UART_Receive_SIM_Buffer(&uart1, (unsigned char *)buf, 30, 500);
	//Delay_ms(1000);
}while(!strstr2(buf, "OK"));
UART_Transmit_Buffer(&uart2, (unsigned char *)buf, strlen(buf), '\0'); // In nguyên văn mảng buf
UART_Transmit_Buffer(&uart2, (unsigned char *)"\r\n", 2, '\0');
//my_sprintf(cmd, 50, "AT+IPR=9600\r\n");
//	UART_Transmit_Buffer(&uart1, (unsigned char *)cmd, strlen(cmd), '\n');
//	UART_Receive_SIM_Buffer(&uart1, (unsigned char *)buf, 50, 1000);

	my_sprintf(cmd,my_sizeof(cmd), "AT+CFUN=1\r\n");
	do {
			clear_mem(buf, 50);
			UART_Transmit_Buffer(&uart1, (unsigned char *)cmd, strlen(cmd),'\n');

			// Lệnh này tốn nhiều thời gian, set timeout cao lên một chút
			UART_Receive_SIM_Buffer(&uart1, (unsigned char *)buf, 50, 10000);
			//Delay_ms(200);
			// Nếu chưa thấy OK, nghỉ 1 giây thực tế rồi mới gửi lại lệnh
					if(!strstr2(buf, "OK")) {
						Delay_ms(1000);
					}
		} while(!strstr2(buf, "OK")); // Chờ đến khi nào module hết "bận" và trả về OK
	UART_Transmit_Buffer(&uart2, (unsigned char *)buf, strlen(buf), '\0'); // In nguyên văn mảng buf
	UART_Transmit_Buffer(&uart2, (unsigned char *)"\r\n", 2, '\0');

		// 4. Nếu vượt qua được 3 vòng lặp trên nghĩa là thành công 100%
		my_sprintf(msg, my_sizeof(msg), "Connect Success!!!\r\n");
		UART_Transmit_Buffer(&uart2, (unsigned char *)msg, strlen(msg),'\n');
return 0;
}

unsigned char Send_Command(unsigned char *cmd, unsigned int size);
unsigned char SIM_Check_NetWork(void)
{
	char cmd[50] = {0};
	char msg[50] = {0};
	char buf[50] = {0};
	my_sprintf(cmd, my_sizeof(cmd), "AT+CPIN?\r\n");
	UART_Transmit_Buffer(&uart1, (unsigned char *)cmd, strlen(cmd), '\n');
	UART_Receive_SIM_Buffer(&uart1, (unsigned char *)buf, 30, 500);
	Delay_ms(5000);
	UART_Transmit_Buffer(&uart2, (unsigned char *)buf, strlen(buf), '\0'); // In nguyên văn mảng buf
	UART_Transmit_Buffer(&uart2, (unsigned char *)"\r\n", 2, '\0');
	if(strstr2(buf, "READY"))
	{
		my_sprintf(msg, my_sizeof(msg),"SIM READY!\r\n");
		UART_Transmit_Buffer(&uart2, (unsigned char *)msg, strlen(msg),'\n');
		clear_mem(buf, 50);
	}

	my_sprintf(cmd, my_sizeof(cmd),"AT+CSQ\r\n");
	UART_Transmit_Buffer(&uart1, (unsigned char *)cmd, strlen(cmd), '\n');
	UART_Receive_SIM_Buffer(&uart1, (unsigned char *)buf, 30, 500);
	Delay_ms(2000);
	my_sprintf(msg, my_sizeof(msg),"Signal Quality!\r\n");
	UART_Transmit_Buffer(&uart2, (unsigned char *)msg, strlen(msg),'\n');

	my_sprintf(msg,my_sizeof(msg), buf);
	UART_Transmit_Buffer(&uart2, (unsigned char *)msg, strlen(msg),'\0');
	clear_mem(buf, 50);
	do
	{
		my_sprintf(cmd, my_sizeof(cmd),"AT+CREG?\r\n");
		UART_Transmit_Buffer(&uart1, (unsigned char *)cmd, strlen(cmd), '\n');
		UART_Receive_SIM_Buffer(&uart1, (unsigned char *)buf, 30, 500);
		Delay_ms(2000);

	}while(!strstr2(buf, "0,1"));
	clear_mem(buf, 50);
	return 0;

}
unsigned char SIM_SMS_Mode(void)
{
	char cmd[50] = {0};
	char msg[50] = {0};
	char buf[50] = {0};
	my_sprintf(cmd,my_sizeof(cmd), "AT+CMGF=1\r\n");
	UART_Transmit_Buffer(&uart1, (unsigned char *)cmd, strlen(cmd), '\n');
	UART_Receive_SIM_Buffer(&uart1, (unsigned char *)buf, 30, 500);
	Delay_ms(2000);
	if(strstr2(buf, "OK"))
	{
		my_sprintf(msg,my_sizeof(msg), "SIM IN TEXT MODE!\r\n");
		UART_Transmit_Buffer(&uart2, (unsigned char *)msg, strlen(msg),'\n');
		clear_mem(buf, 50);
	}
	my_sprintf(cmd,my_sizeof(cmd), "AT+CSCS=\"GSM\"\r\n");
	UART_Transmit_Buffer(&uart1, (unsigned char *)cmd, strlen(cmd), '\n');
	UART_Receive_SIM_Buffer(&uart1, (unsigned char *)buf, 30, 500);
	Delay_ms(2000);
	if(strstr2(buf, "OK"))
	{
		my_sprintf(msg,my_sizeof(msg), "GSM!\r\n");
		UART_Transmit_Buffer(&uart2, (unsigned char *)msg, strlen(msg),'\n');
		clear_mem(buf, 50);
	}
	return 0;
}
unsigned char buff_sensms[100] = {0};
unsigned char SIM_Send_SMS(unsigned char *phone, unsigned char *text)
{
	unsigned char cmd[50] = {0};
	unsigned char msg[50] = {0};
	unsigned char buf[50] = {0};
	long int start_ms;

		volatile char dummy;
		dummy = READ_FIELD(USART_SR(uart1.baseAddress), 0, 7);
		dummy = READ_FIELD(USART_DR(uart1.baseAddress), 0, 7);
		(void)dummy;

	clear_mem(buf,50);
	UART_Transmit_Buffer(&uart1, (unsigned char *)"AT+CMGS=\"", 9, '\0');
	UART_Transmit_Buffer(&uart1, phone, strlen(phone), '\0');
	UART_Transmit_Buffer(&uart1, (unsigned char *)"\"\r\n", 3, '\0');
//	UART_Transmit_Buffer(&uart1, (unsigned char *)cmd, strlen(cmd), '\0');
	//UART_Receive_SIM_Buffer_IT(&uart1, (unsigned char *)buf, 30, 'k');
	start_ms = SysTick_current_ms;
	while(SysTick_current_ms - start_ms < 5000)
	{
		if(strstr2(buff_sensms, (unsigned char*)">")) break;
		else {
			IMU_ReceiveIMUData(&myIMUData, &myI2C);
			if (IMU_HasCollision(&myIMUData)) {
				hasCollision = 1;
			}
		}
	}

		my_sprintf(msg, my_sizeof(msg), "\r\nSIM TRA LOI LENH CMGS: \r\n");
		UART_Transmit_Buffer(&uart2, (unsigned char *)msg, strlen(msg), '\0');
		UART_Transmit_Buffer(&uart2, (unsigned char *)"\r\n", 2, '\0');
		UART_Transmit_Buffer(&uart2, (unsigned char *)buff_sensms, strlen(buff_sensms), '\0'); // In nguyên văn mảng buf
		UART_Transmit_Buffer(&uart2, (unsigned char *)"\r\n", 2, '\0');
		// ---------------------------------------------------------
	if(strstr2(buff_sensms, (unsigned char*)">"))
	{
		my_sprintf(msg,my_sizeof(msg), "KET NOI TOI SDT THANH CONG!\r\n");
		UART_Transmit_Buffer(&uart2, (unsigned char *)msg, strlen(msg),'\n');
		clear_mem((char*)buff_sensms, 100);
		UART_Transmit_Buffer(&uart1, text, strlen(text), '\0');
		UART_Transmit_Byte(&uart1, 0x1A); //GỬI MÃ CHỐT 0x1A BẮT BUỘC

		//UART_Receive_SIM_Buffer(&uart1, (unsigned char *)buf, 30, 20000);
		start_ms = SysTick_current_ms;
		while(SysTick_current_ms - start_ms < 20000)
		{
			if(strstr2(buff_sensms, "OK")) {
						return OK; // Gửi thành công
					}
			if(strstr2(buff_sensms, "ERROR")) {
				my_sprintf((char*)msg, my_sizeof(msg), "GUI SMS THAT BAI (LOI NHA MANG)!!!\r\n");
				                UART_Transmit_Buffer(&uart2, msg, strlen((char*)msg),'\n');

				                // In nguyên văn câu chửi (Ví dụ: +CMS ERROR...) để dễ bắt bệnh
				                UART_Transmit_Buffer(&uart2, buff_sensms, strlen((char*)buff_sensms), '\0');
				                UART_Transmit_Buffer(&uart2, (unsigned char *)"\r\n", 2, '\0');
						return ERROR; // Gửi thất bại
					}
			IMU_ReceiveIMUData(&myIMUData, &myI2C);
			if (IMU_HasCollision(&myIMUData)) {
				hasCollision = 1;
			}
		}
		return ERROR; // Gửi thất bại
		}
	else
		{
				my_sprintf(msg,my_sizeof(msg), "KET NOI TOI SDT THAT BAI!\r\n");
				UART_Transmit_Buffer(&uart2, (unsigned char *)msg, strlen(msg),'\n');
				return ERROR; // Không thấy dấu >
		}

	return OK;
}

