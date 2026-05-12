/*
 * nvic.c
 *
 *  Created on: May 12, 2026
 *      Author: vuxua
 */

#include "nvic.h"



void NVIC__EnableIRQ(unsigned char IRQ)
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

void NVIC_DisableIRQ(unsigned char IRQ)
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

void NVIC_SetPendingIRQ(unsigned char IRQ)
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

unsigned int NVIC__GetPendingIRQ(unsigned char IRQ)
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
void NVIC_ClearPendingIRQ (unsigned char IRQ)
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
void NVIC_SetPriority (unsigned char IRQ, unsigned int priority)
{
	NVIC_IPR[IRQ] = ((priority & 0x0FU) << 4);
}
unsigned int NVIC_GetPriority (unsigned char IRQn);
