/*
 * mcu_stk.c
 *
 *  Created on: May 13, 2026
 *      Author: Duy
 */

#include "mcu_stk.h"

volatile long int SysTick_current_ms = 0;

void SysTick_Init(void) {
    // SysTick timer
    RCC_CFGR &= ~(0xF << 0);

    CLR_BIT(STK_CTRL, 0);

    STK_VAL = 0;
    STK_LOAD = 999;

    CLR_BIT(STK_CTRL, 2);
    SET_BIT(STK_CTRL, 1); // set SysTick interrupt
    SET_BIT(STK_CTRL, 0);
}

void SysTick_Handler(void) {
	SysTick_current_ms++;
}

void Sys_Delay(long int ms)
{
	long int start_ms = SysTick_current_ms;
	while(SysTick_current_ms - start_ms < ms)
	{
		asm("nop");
	}
}
