/*
 * nvic.h
 *
 *  Created on: May 12, 2026
 *      Author: vuxua
 */

#ifndef NVIC_H_
#define NVIC_H_

void NVIC__EnableIRQ();
void NVIC_DisableIRQ();
void NVIC_SetPendingIRQ();
unsigned int NVIC__GetPendingIRQ();
void NVIC_ClearPendingIRQ (IRQn_t IRQn);
void NVIC_SetPriority (IRQn_t IRQn, uint32_t priority);
unsigned int NVIC_GetPriority (IRQn_t IRQn);

#endif /* NVIC_H_ */
