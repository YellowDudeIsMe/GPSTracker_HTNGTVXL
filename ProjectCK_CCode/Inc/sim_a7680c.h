/*
 * sim_a7680c.h
 *
 *  Created on: Apr 28, 2026
 *      Author: vuxua
 */


#ifndef SIM_A7680C_H_
#define SIM_A7680C_H_
#include "mcu_uart.h"
#include "cstring_helper.h"
#define OK 0x0U
#define ERROR 0xFFU
#define STD "0934906182"
#define my_sizeof(var) (unsigned int)((char *)(&(var) + 1) - (char *)(&(var)))
void Delay_ms(unsigned long ms);

char clear_mem(char *buffer, unsigned int size);
char* my_sprintf(char *buffer, unsigned int sizebuf, char *format);

unsigned char SIM_Init(void);
unsigned char Send_Command(unsigned char *cmd, unsigned int size);
unsigned char SIM_Check_NetWork(void);
unsigned char SIM_SMS_Mode(void);
unsigned char SIM_Send_SMS(unsigned char* phone, unsigned char *text);
unsigned char* UART_Receive_SIM_Buffer(UART_Config *tmp, unsigned char *buffer, unsigned int len, unsigned int timeout) ;

#endif /* SIM_A7680C_H_ */
