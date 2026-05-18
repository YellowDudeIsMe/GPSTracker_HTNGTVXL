/*
 * mcu_stk.h
 *
 *  Created on: May 13, 2026
 *      Author: Duy
 */

#ifndef MCU_STK_H_
#define MCU_STK_H_

#include "stm32f103c8t6_macros.h"
#include "stm32f103c8t6_registers.h"

extern volatile long int SysTick_current_ms;

void SysTick_Init(void);
void SysTick_Handler(void);
void Sys_Delay(long int ms);
#endif /* MCU_STK_H_ */
