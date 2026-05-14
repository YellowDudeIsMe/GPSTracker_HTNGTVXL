/*
 * nvic.c
 *
 *  Created on: May 12, 2026
 *      Author: vuxua
 */

#include "nvic.h"



void NVIC_EnableIRQ(IRQ_type IRQ)
{
	unsigned char index = IRQ/32;
	unsigned char bit_pos = IRQ % 32;
	switch (index)
	{
	case 0: SET_BITS(NVIC_ISER0, bit_pos); break;
	case 1: SET_BITS(NVIC_ISER1, bit_pos); break;
	default: SET_BITS(NVIC_ISER2, bit_pos); break;
	}
}

void NVIC_DisableIRQ(IRQ_type IRQ)
{
	unsigned char index = IRQ/32;
	unsigned char bit_pos = IRQ % 32;
	switch (index)
	{
	case 0: SET_BITS(NVIC_ICER0, bit_pos); break;
	case 1: SET_BITS(NVIC_ICER1, bit_pos); break;
	default: SET_BITS(NVIC_ICER2, bit_pos); break;
	}
}

void NVIC_SetPendingIRQ(IRQ_type IRQ)
{
	unsigned char index = IRQ/32;
	unsigned char bit_pos = IRQ % 32;
	switch (index)
	{
	case 0: SET_BITS(NVIC_ISPR0, bit_pos); break;
	case 1: SET_BITS(NVIC_ISPR1, bit_pos); break;
	default: SET_BITS(NVIC_ISPR2, bit_pos); break;
	}
}

unsigned int NVIC_GetPendingIRQ(IRQ_type IRQ)
{
	unsigned char index = IRQ/32;
	unsigned char bit_pos = IRQ % 32;
	unsigned int state;
	switch (index)
	{
	case 0: state = GET_BIT(NVIC_ISPR0, bit_pos); break;
	case 1: state = GET_BIT(NVIC_ISPR1, bit_pos); break;
	default: state = GET_BIT(NVIC_ISPR2, bit_pos); break;
	}
	return state;
}
void NVIC_ClearPendingIRQ (IRQ_type IRQ)
{
	unsigned char index = IRQ/32;
	unsigned char bit_pos = IRQ % 32;
	switch (index)
	{
	case 0: SET_BITS(NVIC_ICPR0, bit_pos); break;
	case 1: SET_BITS(NVIC_ICPR1, bit_pos); break;
	default: SET_BITS(NVIC_ICPR2, bit_pos); break;
	}
}
void NVIC_SetPriority (IRQ_type IRQ, unsigned int priority)
{
	NVIC_IPR[IRQ] = ((priority & 0x0FU) << 4);
}
unsigned int NVIC_GetPriority (IRQ_type IRQn)
{
	unsigned int priority = (NVIC_IPR[IRQn] >> 4);
	    return priority;
}
