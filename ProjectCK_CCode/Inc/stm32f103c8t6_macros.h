/*
 * stm32f103c8t6_macros.h
 *
 *  Created on: Apr 3, 2026
 *      Author: Duy
 */

#ifndef STM32F103C8T6_MACROS_H_
#define STM32F103C8T6_MACROS_H_

// ---------------------------------------
// 				Useful macros
// ---------------------------------------

#define SET_BIT(REG32, BITPOS) ((REG32) |= 1U << (BITPOS))
#define CLR_BIT(REG32, BITPOS) ((REG32) &= ~(1U << (BITPOS)))
#define TOG_BIT(REG32, BITPOS) ((REG32) ^= 1U << (BITPOS))
#define GET_BIT(REG32, BITPOS) ((REG32) >> (BITPOS) & 1U)

#endif /* STM32F103C8T6_MACROS_H_ */
