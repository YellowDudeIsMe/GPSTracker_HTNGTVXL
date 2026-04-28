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
void Delay_ms(unsigned long ms);



unsigned char SIM_Init(void);
unsigned char Send_Command(unsigned char *cmd, unsigned int size);
unsigned char SIM_Check_NetWork(void);
unsigned char SIM_SMS_Mode(void);
unsigned char SIM_Send_SMS(unsigned char *phone, unsigned char *text);

#endif /* SIM_A7680C_H_ */
