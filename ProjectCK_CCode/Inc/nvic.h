/*
 * nvic.h
 *
 *  Created on: May 12, 2026
 *      Author: vuxua
 */

#ifndef NVIC_H_
#define NVIC_H_

#include "stm32f103c8t6_registers.h"
#include "stm32f103c8t6_macros.h"

// Bảng Vector Table cho STM32F103C8T6 (Medium-density) - RM0008 Table 63

typedef enum {
    WWDG            = 0U,   // Window Watchdog interrupt
    PVD             = 1U,   // PVD through EXTI Line detection interrupt
    TAMPER          = 2U,   // Tamper interrupt
    RTC             = 3U,   // RTC global interrupt
    FLASH           = 4U,   // Flash global interrupt
    RCC             = 5U,   // RCC global interrupt
    EXTI0           = 6U,   // EXTI Line0 interrupt
    EXTI1           = 7U,   // EXTI Line1 interrupt
    EXTI2           = 8U,   // EXTI Line2 interrupt
    EXTI3           = 9U,   // EXTI Line3 interrupt
    EXTI4           = 10U,  // EXTI Line4 interrupt
    DMA1_Channel1   = 11U,  // DMA1 Channel1 global interrupt
    DMA1_Channel2   = 12U,  // DMA1 Channel2 global interrupt
    DMA1_Channel3   = 13U,  // DMA1 Channel3 global interrupt
    DMA1_Channel4   = 14U,  // DMA1 Channel4 global interrupt
    DMA1_Channel5   = 15U,  // DMA1 Channel5 global interrupt
    DMA1_Channel6   = 16U,  // DMA1 Channel6 global interrupt
    DMA1_Channel7   = 17U,  // DMA1 Channel7 global interrupt
    ADC1_2          = 18U,  // ADC1 and ADC2 global interrupt
    USB_HP_CAN_TX   = 19U,  // USB High Priority or CAN TX interrupts
    USB_LP_CAN_RX0  = 20U,  // USB Low Priority or CAN RX0 interrupts
    CAN_RX1         = 21U,  // CAN RX1 interrupt
    CAN_SCE         = 22U,  // CAN SCE interrupt
    EXTI9_5         = 23U,  // EXTI Line[9:5] interrupts
    TIM1_BRK        = 24U,  // TIM1 Break interrupt
    TIM1_UP         = 25U,  // TIM1 Update interrupt
    TIM1_TRG_COM    = 26U,  // TIM1 Trigger and Commutation interrupts
    TIM1_CC         = 27U,  // TIM1 Capture Compare interrupt
    TIM2            = 28U,  // TIM2 global interrupt
    TIM3            = 29U,  // TIM3 global interrupt
    TIM4            = 30U,  // TIM4 global interrupt
    I2C1_EV         = 31U,  // I2C1 event interrupt
    I2C1_ER         = 32U,  // I2C1 error interrupt
    I2C2_EV         = 33U,  // I2C2 event interrupt
    I2C2_ER         = 34U,  // I2C2 error interrupt
    SPI1            = 35U,  // SPI1 global interrupt
    SPI2            = 36U,  // SPI2 global interrupt
    USART1          = 37U,  // USART1 global interrupt (Tương đương UART1)
    USART2          = 38U,  // USART2 global interrupt
    USART3          = 39U,  // USART3 global interrupt
    EXTI15_10       = 40U,  // EXTI Line[15:10] interrupts
    RTCAlarm        = 41U,  // RTC alarm through EXTI line interrupt
    USBWakeUp       = 42U   // USB wakeup from suspend through EXTI line interrupt
} IRQ_type;

// INTERRUPT PRIORITY REGISTER
#define NVIC_IPR    ((volatile unsigned char  *)0xE000E400)

void NVIC__EnableIRQ(IRQ_type IRQ);
void NVIC_DisableIRQ(IRQ_type IRQ);
void NVIC_SetPendingIRQ(IRQ_type IRQ);
unsigned int NVIC__GetPendingIRQ(IRQ_type IRQ);
void NVIC_ClearPendingIRQ (IRQ_type IRQn);
void NVIC_SetPriority (IRQ_type IRQn, unsigned int priority);
unsigned int NVIC_GetPriority (IRQ_type IRQn);

#endif /* NVIC_H_ */
